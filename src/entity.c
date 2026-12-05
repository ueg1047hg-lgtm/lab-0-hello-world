#include <stdio.h> //принты
#include <stdlib.h> //malloc, free
#include <string.h> //sprintf, strcpy
#include "entity.h" //entity.h для работы функций
#include "map.h" //map.h для работы функций

Entity* create_entities(int count) { //функция выделяет память под массив сущностей, возвращает адрес массива
    //принимаем количество
    if (count <= 0) { //если нет ничего
        return NULL;
    }
    Entity *entities = (Entity*)malloc(count * sizeof(Entity)); //выделяем память в куче под count коробок Entity
    if (entities == NULL) {
        printf("ОШИБКА : НЕХВАТКА ПАМЯТИ ПОД СУЩНОСТИ!!!\n"); //проверка на память
        return NULL;
    }
    return entities; //возвращаем адрес массива
}


void free_entities(Entity *entities) { //функция очистки памяти массива сущностей, освобождает память
    //принимаем адрес массива
    if (entities == NULL) { //если и так пустой, пропускаем
        return;
    }
    printf("Память массива сущностей по адресу %p освобождена\n", (void*)entities); //отчёт
    free(entities); //освобождаем память
}


int find_entity(Entity *entities, int count, int x, int y) { //ищем живое на x,y , при успехе = вернуть номер живого в массиве, провал = -1
    //принимаем адрес массива, количество, x,y
    if (entities == NULL) { //защита
        return -1;
    }
    for (int i = 0; i < count; i++) { //перебор всего созданного на этаже
        if (entities[i].is_alive == 1 && entities[i].x == x && entities[i].y == y) { //если живое и координаты совпали
            return i; //возвращаем его номер в массиве
        }
    }
    return -1; //если клетка пустая, возвращаем -1
}


void generate_entities(GameMap *g) { //создаём и расставляем сущности внутри GameMap
    //принимаем коробку мира
    int area = ((*g).x_height_map - 2) * ((*g).y_width_map - 2); //считаем внутреннюю площадь карты без стен
    (*g).entity_count = area / 8; //около 12% клеток будут заняты сущностями (пишем прямо в коробку мира!)
    if ((*g).entity_count < 3) { //если карта мелкая, ставим 3 объекта
        (*g).entity_count = 3;
    }
    (*g).entities = create_entities((*g).entity_count); //функция, сохраняем адрес в коробку мира
    if ((*g).entities == NULL) { //если память не выделилась
        (*g).entity_count = 0;
        return;
    }
    float mult = 1.0f + ((*g).depth + (*g).journey_cards) * 0.2f; //коэффицент усиления сущностей, зависит от глубины из коробки мира и пройденных карт
    for (int i = 0; i < (*g).entity_count; i++) { //заполняем каждую коробку в массиве
        (*g).entities[i].is_alive = 1; //объект живой
        int rx, ry;
        while (1) { //ищем свободную клетку травы
            rx = rand() % ((*g).x_height_map - 2) + 1; //случайный x внутри стен
            ry = rand() % ((*g).y_width_map - 2) + 1; //случайный y внутри стен
            if ((*g).net[rx][ry] == '.' && !(rx == (*g).hero_xpos && ry == (*g).hero_ypos) && find_entity((*g).entities, i, rx, ry) == -1) {
                //если на карте трава И там не стоит герой И там ещё нет другого объекта, то
                break; //нашли место
            }
        }
        (*g).entities[i].x = rx; //записываем x
        (*g).entities[i].y = ry; //записываем y
        int r = rand() % 100; // случайное число от 0 до 99
        if (r < 35) { // 35% шанс на дерево
            int hp = (int)(15 * mult);
            (*g).entities[i] = (Entity){ENT_TREE, 'T', rx, ry, hp, hp, 0, 0, 1, 1};
        } else if (r < 65) { // 30% шанс на камень
            int hp = (int)(20 * mult);
            (*g).entities[i] = (Entity){ENT_ROCK, 'R', rx, ry, hp, hp, 0, 0, 2, 1};
        } else if (r < 80) { // 15% шанс на целебный куст
            (*g).entities[i] = (Entity){ENT_HEAL, '+', rx, ry, 1, 1, 0, 0, 0, 1};
        } else { // 20% шанс на монстра
            int hp = (int)(25 * mult);
            int trophy_loot = rand() % 9 + 1; //случайный трофей = случайный предмет
            (*g).entities[i] = (Entity){ENT_MONSTER, 'M', rx, ry, hp, hp, (int)(6 * mult), (int)(2 * mult), trophy_loot, 1};
        }
    }
}


int give_item(Player *p, int item_id) { // кладём 1 предмет в первый пустой слот рюкзака(успех = 1, провал = 0)
    //принимаем игрока, айди предмета
    for (int i = 0; i < MAX_ITEMS; i++) {
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == item_id) { //если кол-во > 0 И айди совпадает с айди предмета
            (*p).inventory[i] += 1; // +1 в инвентарь
            return 1;
        }
    }
    for (int i = 0; MAX_ITEMS > i; i++) {  //если нет совпадения по айди предмету, то перебор
        if ((*p).inventory[i] == 0) { //если есть пустое место в инвентаре
            (*p).inventory[i] = 1; //добавляем кол-во +1
            (*p).inventory_id[i] = item_id; //айди пишем в инвентарь
            return 1;
        }
    }
    return 0; // свободных слотов нет
}


void interact_resource(GameMap *g, Player *p, int idx, int total_attack, char item_names[][32], char *last_event) { //взаимодействие с ресурсом
    //принимает карту мира, игрока, номер объекта в массиве, силу удара, таблицу названий предметов, последнее событие
    (*g).entities[idx].hp -= total_attack; //отнимаем hp объекта

    if ((*g).entities[idx].hp <= 0) { //если хп меньше 0 
        (*g).entities[idx].is_alive = 0; //объект умирает
        (*g).mined_count++; //+1 к добытым ресам
        (*p).stats.resources_mined++; // +1 к добытым ресам в стате игрока
        int item_id = (*g).entities[idx].drop_item_id; //получаем айди предмета

        if (give_item(p, item_id) == 1) { //если предмет положился в рюкзак
            sprintf(last_event, "Вы добыли: %s", item_names[item_id]);
        } else { //иначе
            sprintf(last_event, "Рюкзак полный. %s пропал...", item_names[item_id]);
        }
    } else {
        sprintf(last_event, "Добыча: удар по ресурсу (осталось %d/%d прочности).", (*g).entities[idx].hp, (*g).entities[idx].max_hp);

    }
}


void interact_heal(GameMap *g, Player *p, int idx, char *last_event) { // целебный куст
    //принимает карту мира, игрока, номер объекта в массиве, последнее событие
    (*g).entities[idx].is_alive = 0; //куст мёртв
    (*p).stats.resources_mined++; // +1 к ресам в стату героя
    (*g).hero_xpos = (*g).entities[idx].x; //меняем позицию героя x в коробке мира
    (*g).hero_ypos = (*g).entities[idx].y; //меняем позицию героя y в коробке мира
    (*p).x = (*g).hero_xpos; //записываем в коробку игрока x
    (*p).y = (*g).hero_ypos; //записываем в коробку игрока y

    (*p).hp += 20; //добавляем hp в коробку игрока
    if ((*p).hp > (*p).max_hp) { //если хп >максимального
        (*p).hp = (*p).max_hp; //хп = максимальному
    }

    (*p).stamina += 15; //получаем стамину
    if ((*p).stamina > (*p).max_stamina) {
        (*p).stamina = (*p).max_stamina;
    }

    strcpy(last_event, "Вы съели целебный куст (+20 здоровья, +15 стамины)");
}


void interact_monster(GameMap *g, Player *p, int idx, int total_attack, int total_defense, char *last_event) { // взаимодействие с монстром
    //принимаем карту мира, игрока, номер объекта в массиве, атаку, защиту, последнее событие
    int dmg_to_mob = total_attack - ((*g).entities[idx].defense / 2); //атака мобу = атаке - (защита монстра / 2)
    if (1 > dmg_to_mob) { //если урон меньше 1
        dmg_to_mob = 1; //урон по монстру = 1
    }
    if (dmg_to_mob > (*p).stats.max_dmg_dealt) { // если побили рекорд ударом
    (*p).stats.max_dmg_dealt = dmg_to_mob; // запись рекорда нанесённого урона
    }
    (*g).entities[idx].hp -= dmg_to_mob; //отнимаем хп у моба

    if (0 >= (*g).entities[idx].hp) { //если 0>= хп моба
        (*g).entities[idx].is_alive = 0; //моб мёртв
        (*g).killed_count++; //+1 к кол-ву убитых
        (*p).stats.monsters_killed++; // +1 к убитым тварям в стату героя
        (*p).gold += 15 + (*g).depth * 5; //+ 15 + глубину * 5 золота в карман игрока

        if (13 > (rand() % 100) && give_item(p, (*g).entities[idx].drop_item_id) == 1) { //если (шанс 13%) И получили предмет/награду в инвентарь
            strcpy(last_event, "Монстр убит! Получено золото и трофей.");
        } else {
            strcpy(last_event, "Монстр убит! Получено золото.");
        }
    } else {
        int dmg_to_hero = (*g).entities[idx].attack - (total_defense / 2); //урон герою = атака моба - (защита / 2)
        if (1 > dmg_to_hero) { //минимум 1 урон
            dmg_to_hero = 1;
        }
        if (dmg_to_hero > (*p).stats.max_dmg_taken) { // если монстр побил рекорд по удару в героя
        (*p).stats.max_dmg_taken = dmg_to_hero; // запись рекорда полученного урона
        }
        (*p).hp -= dmg_to_hero; //отнимаем хп герою
        sprintf(last_event, "Битва: вы нанесли %d урона (у монстра %d/%d HP). Он ударил в ответ на %d...", dmg_to_mob, (*g).entities[idx].hp, (*g).entities[idx].max_hp, dmg_to_hero);

    }
}


void interact_entity(GameMap *g, Player *p, int idx, char (*item_names)[32], char *last_event) { // взаимодействия со всеми сущностями
    //принимаем карту мира, игрока, номер объекта в массиве, предметы, последнее событие
    int total_attack = (*p).attack; //тотал атак = атака игрока
    int total_defense = (*p).defense; //тотал защита = защита игрока
    for (int i = 0; i != MAX_ITEMS; i++) { //перебор по предметам
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 4) { //если кол-во > 0 и айди предмета = 4
            total_attack += 3; //атака увеличивается за счёт мотыги
        }
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 9) { //если кол-во > 0 и айди предмета = 9
            total_defense += 2; //защита увеличивается за счёт рюкзака
        }
    }

    (*p).stamina -= 2; //стамина за взаимодействие с сущностью отнимает -2

    if ((*g).entities[idx].type == ENT_TREE || (*g).entities[idx].type == ENT_ROCK) { //если тип дерево или камень
        interact_resource(g, p, idx, total_attack, item_names, last_event); //вызываем функцию взаимодействия с ресурсом
    } else if ((*g).entities[idx].type == ENT_HEAL) { //если целебный куст
        interact_heal(g, p, idx, last_event); //функция куста
    } else if ((*g).entities[idx].type == ENT_MONSTER) { //если монстр
        interact_monster(g, p, idx, total_attack, total_defense, last_event); //функция монстра
    }
}


void move_monsters(GameMap *g, Player *p, int *monster_dmg) { //ход монстров в фазу апдейт
    //принимает коробку мира, игрока, урон монстра
    int total_attack = (*p).attack; //базовая атака
    int total_defense = (*p).defense; //базовая защита
    for (int i = 0; i < MAX_ITEMS; i++) { //проверяем рюкзак
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 4) { //если есть Мотыга (id=4)
            total_attack += 3;
        }
        if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 9) { //если есть Рюкзак (id=9)
            total_defense += 2;
        }
    }

    *monster_dmg = 0;
    if ((*g).entities == NULL || p == NULL) { //защита
        return;
    }

    for (int i = 0; i != (*g).entity_count; i++) { //перебор всех сущностей
        if ((*g).entities[i].is_alive == 0 || (*g).entities[i].type != ENT_MONSTER) { //если мёртв или не монстр
            continue; //пропускаем
        }

        int mx = (*g).entities[i].x; //текущий x монстра
        int my = (*g).entities[i].y; //текущий y монстра

        int dir = rand() % 4; //случайное направление (0-вверх, 1-вниз, 2-влево, 3-вправо)
        if (dir == 0) mx -= 1;
        else if (dir == 1) mx += 1;
        else if (dir == 2) my -= 1;
        else if (dir == 3) my += 1;

        if (mx == -1 || mx == (*g).x_height_map || my == -1 || my == (*g).y_width_map) { //нельзя за границы карты
            continue;
        }

        if (mx == (*g).hero_xpos && my == (*g).hero_ypos) { //если монстр шагает на клетку игрока
            int dmg = (*g).entities[i].attack - (total_defense / 2); //урон = урон атакующего - (защита защищающегося / 2)
            if (dmg < 1) dmg = 1; //не менее 1 урона
            if (dmg > (*p).stats.max_dmg_taken) { // запись рекорда полученного урона ходящим мобом
            (*p).stats.max_dmg_taken = dmg;
            }
            (*p).hp -= dmg; //наносим первый удар игроку
            *monster_dmg += dmg; //записываем сколько урона нанёс монстр
            continue;
        }

        if ((*g).net[mx][my] == '.' && find_entity((*g).entities, (*g).entity_count, mx, my) == -1) {
            //если на клетке трава и там нет других живых объектов
            (*g).entities[i].x = mx; //монстр шаг сделал по x
            (*g).entities[i].y = my; //монстр шаг сделал по y
        }
    }
}


