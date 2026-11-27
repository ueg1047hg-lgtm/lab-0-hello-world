#include <stdio.h> //принты
#include <stdlib.h> //malloc, free
#include <string.h> //sprintf, strcpy
#include "entity.h" //entity.h для работы функций
#include "map.h" //map.h для работы функций

Entity* create_entities(int count) { //функция выделяет память под массив сущностей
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


void free_entities(Entity *entities) { //функция очистки памяти массива сущностей
    if (entities == NULL) { //если и так пустой, пропускаем
        return;
    }
    printf("Память массива сущностей по адресу %p освобождена\n", (void*)entities); //отчёт
    free(entities); //освобождаем память
}


int find_entity(Entity *entities, int count, int x, int y) { //ищем живое на клетках (x, y)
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


void generate_entities(GameMap *g) { //создаём и расставляем сущности внутри коробки GameMap
    int area = ((*g).x_height_map - 2) * ((*g).y_width_map - 2); //считаем внутреннюю площадь карты без стен
    (*g).entity_count = area / 8; //около 12% клеток будут заняты сущностями (пишем прямо в коробку мира!)
    if ((*g).entity_count < 3) { //если карта мелкая, ставим 3 объекта
        (*g).entity_count = 3;
    }

    (*g).entities = create_entities((*g).entity_count); //выделяем память и сохраняем адрес в коробку мира
    if ((*g).entities == NULL) { //если память не выделилась
        (*g).entity_count = 0;
        return;
    }

    float mult = 1.0f + (*g).depth * 0.2f; //коэффицент усиления сущностей, зависит от глубины из коробки мира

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

        int r = rand() % 100; //случайное число от 0 до 99
        if (r < 35) { //35% шанс на дерево
            (*g).entities[i].type = ENT_TREE; //вносим тип как дерево в коробку
            (*g).entities[i].symbol = 'T'; //вводим символ в коробку
            (*g).entities[i].max_hp = (int)(15 * mult); //прочность растёт коэффицентно
            (*g).entities[i].hp = (*g).entities[i].max_hp; //hp вводим какое
            (*g).entities[i].attack = 0; //дерево не бьёт(пока что)
            (*g).entities[i].defense = 0;
            (*g).entities[i].drop_item_id = 1; //айди 1 - Дерево
        } else if (r < 65) { //30% шанс на камень
            (*g).entities[i].type = ENT_ROCK; //тип = камень
            (*g).entities[i].symbol = 'R'; //символ
            (*g).entities[i].max_hp = (int)(20 * mult); //камень прочный
            (*g).entities[i].hp = (*g).entities[i].max_hp; //hp 
            (*g).entities[i].attack = 0; //камень не бьёт(пока что)
            (*g).entities[i].defense = 0;
            (*g).entities[i].drop_item_id = 2; //айди 2 - Камень
        } else if (r < 80) { //15% шанс на целебный куст
            (*g).entities[i].type = ENT_HEAL;
            (*g).entities[i].symbol = '+';
            (*g).entities[i].max_hp = 1;
            (*g).entities[i].hp = 1;
            (*g).entities[i].attack = 0;
            (*g).entities[i].defense = 0;
            (*g).entities[i].drop_item_id = 0; //куст не падает, он лечит
        } else { //20% шанс на монстра
            (*g).entities[i].type = ENT_MONSTER;
            (*g).entities[i].symbol = 'M';
            (*g).entities[i].max_hp = (int)(25 * mult); //здоровье монстра коэффицетно
            (*g).entities[i].hp = (*g).entities[i].max_hp;
            (*g).entities[i].attack = (int)(6 * mult); //урон монстра коэффицетно
            (*g).entities[i].defense = (int)(2 * mult); //защита монстра коэффицетно
            (*g).entities[i].drop_item_id = 3; //айди 3 - трофей выпадет
        }
    }
}


void interact_entity(GameMap *g, Player *p, int idx, char item_names[][32], char *last_event) { //взаимодействие игрока с существом
                                                                                                // под номером idx
    (*p).stamina -= 2; //тратим 2 выносливости на действие

    if ((*g).entities[idx].type == ENT_TREE || (*g).entities[idx].type == ENT_ROCK) { //если это дерево или камень
        (*g).entities[idx].hp -= (*p).attack; //уменьшаем хп на атаку

        if ((*g).entities[idx].hp <= 0) { //если прочность упала до <=0
            (*g).entities[idx].is_alive = 0; //оно умерло
            (*g).mined_count++; //+1 добытый ресурс в статистику похода
            int item_id = (*g).entities[idx].drop_item_id; //берём айди предмета (1-дерево, 2-камень)
            int added = 0; //флаг, влезло ли в рюкзак
            for (int i = 0; i < MAX_ITEMS; i++) { //перебор, ищем первый свободный слот (равный 0)
                if ((*p).inventory[i] == 0) { //если слот пустой
                    (*p).inventory[i] = 1; //кладём 1 штуку
                    (*p).inventory_id[i] = item_id; //записываем айди предмета
                    added = 1; //отмечаем, что положили
                    break; //выходим из цикла
                }
            }

            if (added == 1) {
                strcpy(last_event, "Ресурс добыт и добавлен в рюкзак!");
            } else {
                strcpy(last_event, "Рюкзак полный. Предмет пропал..."); //если свободных слотов нет
            }
        } else { //если ресурс ещё не дорубили
            strcpy(last_event, "Добыча: удар по ресурсу.");
        }
    }
    
    else if ((*g).entities[idx].type == ENT_HEAL) { //если это целебный куст '+'
        (*g).entities[idx].is_alive = 0; //куст умер
        (*g).hero_xpos = (*g).entities[idx].x; //герой встаёт на клетку куста
        (*g).hero_ypos = (*g).entities[idx].y;
        (*p).x = (*g).hero_xpos; //обновили координаты в коробке игрока
        (*p).y = (*g).hero_ypos;

        (*p).hp += 20; // +20 здоровья
        if ((*p).hp > (*p).max_hp) {
            (*p).hp = (*p).max_hp;
        } //не выше максимума

        (*p).stamina += 15; // +15 выносливости
        if ((*p).stamina > (*p).max_stamina) {
            (*p).stamina = (*p).max_stamina; 
        }//не выше максимума

        strcpy(last_event, "Вы съели целебный куст (+20 здоровья, +15 стамины)");
    }
    
    else if ((*g).entities[idx].type == ENT_MONSTER) { //если это монстр 'M'
        int dmg_to_mob = (*p).attack - ((*g).entities[idx].defense / 2); //урон = атака бьющего - (защита защищающегося / 2),
        if (dmg_to_mob < 1) dmg_to_mob = 1; //но не менее 1 ед. урона
        (*g).entities[idx].hp -= dmg_to_mob; //наносим урон монстру

        if ((*g).entities[idx].hp <= 0) { //если у монстра нет хп
            (*g).entities[idx].is_alive = 0; //монстр умер
            (*g).killed_count++; //+1 убитый монстр в статистику
            int gold_drop = 15 + (*g).depth * 5; //награда золотом (растёт с глубиной)
            (*p).gold += gold_drop; //добавляем золото игроку

            int got_trophy = 0; //флаг выпадения трофея
            if ((rand() % 100) < 13) { //с шансом 13% падает трофейный предмет
                int item_id = (*g).entities[idx].drop_item_id;
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if ((*p).inventory[i] == 0) {
                        (*p).inventory[i] = 1;
                        (*p).inventory_id[i] = item_id;
                        got_trophy = 1;
                        break;
                    }
                }
            }

            if (got_trophy == 1) {
                strcpy(last_event, "Монстр убит! Получено золото и трофей!");
            } else {
                strcpy(last_event, "Монстр убит! Получено золото.");
            }
        } else { //если монстр выжил, он бьёт
            int dmg_to_hero = (*g).entities[idx].attack - ((*p).defense / 2); //урон героя = аттака атакующего - (защита / 2)
            if (dmg_to_hero < 1) dmg_to_hero = 1; //не менее 1 урона
            (*p).hp -= dmg_to_hero; //отнимаем здоровье у героя
            strcpy(last_event, "Битва. Вы ударили монстра. Он ударил в ответ...");
        }
    }
}


void move_monsters(GameMap *g, Player *p, int *monster_dmg) { //ход монстров в фазу апдейт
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
            int dmg = (*g).entities[i].attack - ((*p).defense / 2); //урон = урон атакующего - (защита защищающегося / 2)
            if (dmg < 1) dmg = 1; //не менее 1 урона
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


