#include <stdio.h> //принты
#include <stdlib.h> //malloc, free
#include <string.h> //sprintf, strcpy
#include "entity.h" //коробка Entity и объявления функций
#include "map.h" //коробка карты

Entity* create_entities(int count) { //выделяем память под массив сущностей и отдаём адрес
    //принимаем количество
    if (count <= 0) { //создавать нечего
        return NULL;
    }

    Entity *entities = (Entity*)malloc(count * sizeof(Entity)); //берём память под count коробок Entity
    if (entities == NULL) {
        printf("ОШИБКА : НЕХВАТКА ПАМЯТИ ПОД СУЩНОСТИ!!!\n"); //память не дали
        return NULL;
    }
    return entities; //отдаём адрес массива
}


void free_entities(Entity *entities) { //чистим память массива сущностей
    //принимаем адрес массива
    if (entities == NULL) { //и так пусто, значит нечего делать
        return;
    }

    printf("Память массива сущностей по адресу %p освобождена\n", (void*)entities); //отчитываемся
    free(entities); //освобождаем память
}


int find_entity(Entity *entities, int count, int x, int y) { //ищем живое на x,y: успех = номер в массиве, провал = -1
    //принимаем адрес массива, количество и координаты
    if (entities == NULL) { //защита
        return -1;
    }

    for (int i = 0; i < count; i++) { //перебираем всё, что создали на этаже
        if (entities[i].is_alive == 1 && entities[i].x == x && entities[i].y == y) { //живое и координаты совпали
            return i; //отдаём номер в массиве
        }
    }
    return -1; //клетка пустая
}


void generate_entities(GameMap *g) { //создаём и расставляем сущности внутри GameMap
    //принимаем коробку мира
    int area = ((*g).x_height_map - 2) * ((*g).y_width_map - 2); //считаем внутреннюю площадь без стен
    (*g).entity_count = area / 8; //примерно 12% клеток будут заняты сущностями
    if ((*g).entity_count < 3) { //карта мелкая, значит ставим хотя бы три объекта
        (*g).entity_count = 3;
    }

    (*g).entities = create_entities((*g).entity_count); //выделяем память и кладём адрес в коробку мира
    if ((*g).entities == NULL) { //память не выделилась
        (*g).entity_count = 0;
        return;
    }
    float mult = 1.0f + ((*g).depth + (*g).journey_cards) * 0.2f; //коэффициент усиления, зависит от глубины и пройденных карт
    for (int i = 0; i < (*g).entity_count; i++) { //заполняем каждую коробку в массиве
        (*g).entities[i].is_alive = 1; //объект живой
        int rx, ry;
        while (1) { //ищем свободную клетку травы
            rx = rand() % ((*g).x_height_map - 2) + 1; //случайный x внутри стен
            ry = rand() % ((*g).y_width_map - 2) + 1; //случайный y внутри стен
            if ((*g).net[rx][ry] == '.' && !(rx == (*g).hero_xpos && ry == (*g).hero_ypos) && find_entity((*g).entities, i, rx, ry) == -1) {
                //на клетке трава, героя там нет и другого объекта тоже нет
                break; //место нашли
            }
        }
        (*g).entities[i].x = rx; //записываем x
        (*g).entities[i].y = ry; //записываем y
        int r = rand() % 100; //случайное число от 0 до 99
        if (r < 35) { //35% шанс на дерево
            int hp = (int)(15 * mult);
            (*g).entities[i] = (Entity){ENT_TREE, 'T', rx, ry, hp, hp, 0, 0, 1, 1};
        } else if (r < 65) { //30% шанс на камень
            int hp = (int)(20 * mult);
            (*g).entities[i] = (Entity){ENT_ROCK, 'R', rx, ry, hp, hp, 0, 0, 2, 1};
        } else if (r < 80) { //15% шанс на целебный куст
            (*g).entities[i] = (Entity){ENT_HEAL, '+', rx, ry, 1, 1, 0, 0, 0, 1};
        } else { //20% шанс на монстра
            if ((*g).in_cave == 0 && rand() % 3 != 0) { //в лесу пропускаем 2 из 3 монстров, оставляем треть
                (*g).entities[i].is_alive = 0; //клетка остаётся пустой травой
                continue;
            }
            int hp = (int)(25 * mult);
            int trophy_loot = rand() % 9 + 1; //случайный трофей, то есть случайный предмет
            (*g).entities[i] = (Entity){ENT_MONSTER, 'M', rx, ry, hp, hp, (int)(6 * mult), (int)(2 * mult), trophy_loot, 1};
        }
    }
}


int give_item(Player *p, int item_id) { //кладём один предмет в первый пустой слот рюкзака: 1 = успех, 0 = провал
    //принимаем игрока и айди предмета
    for (int i = 0; i < MAX_ITEMS; i++) {
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == item_id) { //количество больше нуля и айди совпал
            (*p).inventory[i] += 1; //просто добавляем ещё одну штуку
            return 1;
        }
    }
    for (int i = 0; i < MAX_ITEMS; i++) {  //совпадения по айди не было, ищем пустой слот
        if ((*p).inventory[i] == 0) { //место свободно
            (*p).inventory[i] = 1; //кладём одну штуку
            (*p).inventory_id[i] = item_id; //и пишем айди
            return 1;
        }
    }
    return 0; //свободных слотов нет
}


void interact_resource(GameMap *g, Player *p, int idx, int total_attack, char item_names[][32], char *last_event) { //взаимодействие с ресурсом
    //принимает карту мира, игрока, номер объекта, силу удара, таблицу названий и последнее событие
    (*g).entities[idx].hp -= total_attack; //отнимаем у объекта здоровье

    if ((*g).entities[idx].hp <= 0) { //здоровье кончилось
        (*g).entities[idx].is_alive = 0; //объект умирает
        (*g).mined_count++; //плюс один добытый ресурс
        (*p).stats.resources_mined++; //и в стату игрока тоже
        int item_id = (*g).entities[idx].drop_item_id; //берём айди выпавшего предмета

        if (give_item(p, item_id) == 1) { //предмет влез в рюкзак
            sprintf(last_event, "Вы добыли: %s", item_names[item_id]);
        } else {
            sprintf(last_event, "Рюкзак полный. %s пропал...", item_names[item_id]);
        }
    } else {
        sprintf(last_event, "Добыча: удар по ресурсу (осталось %d/%d прочности).", (*g).entities[idx].hp, (*g).entities[idx].max_hp);

    }
}


void interact_heal(GameMap *g, Player *p, int idx, char *last_event) { //целебный куст
    //принимает карту мира, игрока, номер объекта и последнее событие
    (*g).entities[idx].is_alive = 0; //куст съеден, он больше не живой
    (*p).stats.resources_mined++; //плюс ресурс в стату героя
    (*g).hero_xpos = (*g).entities[idx].x; //ставим героя на x куста
    (*g).hero_ypos = (*g).entities[idx].y; //и на y
    (*p).x = (*g).hero_xpos; //записываем x в коробку игрока
    (*p).y = (*g).hero_ypos; //и y

    (*p).hp += 20; //добавляем здоровье
    if ((*p).hp > (*p).max_hp) { //перелечились
        (*p).hp = (*p).max_hp; //обрезаем до максимума
    }

    (*p).stamina += 15; //добавляем выносливость
    if ((*p).stamina > (*p).max_stamina) {
        (*p).stamina = (*p).max_stamina;
    }

    strcpy(last_event, "Вы съели целебный куст (+20 здоровья, +15 стамины)");
}


void interact_monster(GameMap *g, Player *p, int idx, int total_attack, int total_defense, char *last_event) { //взаимодействие с монстром
    //принимаем карту мира, игрока, номер объекта, атаку, защиту и последнее событие
    int dmg_to_mob = total_attack - ((*g).entities[idx].defense / 2); //урон мобу = атака минус половина защиты монстра
    if (dmg_to_mob < 1) { //урон меньше единицы
        dmg_to_mob = 1; //делаем минимум один
    }

    if (dmg_to_mob > (*p).stats.max_dmg_dealt) { //побили рекорд ударом
        (*p).stats.max_dmg_dealt = dmg_to_mob; //записываем рекорд нанесённого урона
    }
    (*g).entities[idx].hp -= dmg_to_mob; //отнимаем здоровье у моба

    if ((*g).entities[idx].hp <= 0) { //здоровье моба кончилось
        (*g).entities[idx].is_alive = 0; //моб мёртв
        (*g).killed_count++; //плюс один убитый
        (*p).stats.monsters_killed++; //и в стату героя тоже
        (*p).gold += 15 + (*g).depth * 5; //в карман падает 15 плюс глубина на пять

        if ((rand() % 100) < 13 && give_item(p, (*g).entities[idx].drop_item_id) == 1) { //шанс 13% и предмет влез в рюкзак
            strcpy(last_event, "Монстр убит! Получено золото и трофей.");
        } else {
            strcpy(last_event, "Монстр убит! Получено золото.");
        }
    } else {
        int dmg_to_hero = (*g).entities[idx].attack - (total_defense / 2); //урон герою = атака моба минус половина защиты
        if (dmg_to_hero < 1) { //минимум один урон
            dmg_to_hero = 1;
        }

        if (dmg_to_hero > (*p).stats.max_dmg_taken) { //монстр побил рекорд по урону в героя
            (*p).stats.max_dmg_taken = dmg_to_hero; //записываем рекорд полученного урона
        }
        (*p).hp -= dmg_to_hero; //отнимаем здоровье у героя
        sprintf(last_event, "Битва: вы нанесли %d урона (у монстра %d/%d HP). Он ударил в ответ на %d...", dmg_to_mob, (*g).entities[idx].hp, (*g).entities[idx].max_hp, dmg_to_hero);

    }
}


void interact_entity(GameMap *g, Player *p, int idx, char (*item_names)[32], char *last_event) { //взаимодействие со всеми сущностями
    //принимает карту мира, игрока, номер объекта, предметы и последнее событие
    int total_attack = (*p).attack; //атака игрока
    int total_defense = (*p).defense; //защита игрока
    for (int i = 0; i != MAX_ITEMS; i++) { //перебираем предметы
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 4) { //количество больше нуля и айди равно 4
            total_attack += 3; //мотыга даёт плюс три к атаке
        }

        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 9) { //количество больше нуля и айди равно 9
            total_defense += 2; //рюкзак даёт плюс два к защите
        }
    }

    (*p).stamina -= 2; //взаимодействие съедает две выносливости

    if ((*g).entities[idx].type == ENT_TREE || (*g).entities[idx].type == ENT_ROCK) { //дерево или камень
        interact_resource(g, p, idx, total_attack, item_names, last_event); //работаем как с ресурсом
    } else if ((*g).entities[idx].type == ENT_HEAL) { //целебный куст
        interact_heal(g, p, idx, last_event); //лечимся
    } else if ((*g).entities[idx].type == ENT_MONSTER) { //монстр
        interact_monster(g, p, idx, total_attack, total_defense, last_event); //деремся
    }
}


void move_monsters(GameMap *g, Player *p, int *monster_dmg) { //ход монстров в фазу обновления
    //принимает коробку мира, игрока и урон монстра
    int total_attack = (*p).attack; //базовая атака
    int total_defense = (*p).defense; //базовая защита
    for (int i = 0; i < MAX_ITEMS; i++) { //проверяем рюкзак
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 4) { //есть мотыга (id=4)
            total_attack += 3;
        }

        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 9) { //есть рюкзак (id=9)
            total_defense += 2;
        }
    }

    *monster_dmg = 0;
    if ((*g).entities == NULL || p == NULL) { //защита
        return;
    }

    for (int i = 0; i != (*g).entity_count; i++) { //перебираем всех сущностей
        if ((*g).entities[i].is_alive == 0 || (*g).entities[i].type != ENT_MONSTER) { //мёртв или не монстр
            continue; //пропускаем
        }

        int mx = (*g).entities[i].x; //текущий x монстра
        int my = (*g).entities[i].y; //текущий y монстра

        int dir = rand() % 4; //случайное направление: 0 вверх, 1 вниз, 2 влево, 3 вправо
        if (dir == 0) mx -= 1;
        else if (dir == 1) mx += 1;
        else if (dir == 2) my -= 1;
        else if (dir == 3) my += 1;

        if (mx == -1 || mx == (*g).x_height_map || my == -1 || my == (*g).y_width_map) { //за границу нельзя
            continue;
        }

        if (mx == (*g).hero_xpos && my == (*g).hero_ypos) { //монстр шагает прямо на игрока
            int dmg = (*g).entities[i].attack - (total_defense / 2); //урон = атака минус половина защиты
            if (dmg < 1) dmg = 1; //не меньше одного

            if (dmg > (*p).stats.max_dmg_taken) { //ходячий моб побил рекорд полученного урона
                (*p).stats.max_dmg_taken = dmg;
            }
            (*p).hp -= dmg; //бьём игрока
            *monster_dmg += dmg; //запоминаем, сколько влетело
            continue;
        }

        if ((*g).net[mx][my] == '.' && find_entity((*g).entities, (*g).entity_count, mx, my) == -1) {
            //на клетке трава и других живых объектов нет
            (*g).entities[i].x = mx; //монстр шагнул по x
            (*g).entities[i].y = my; //и по y
        }
    }
}
