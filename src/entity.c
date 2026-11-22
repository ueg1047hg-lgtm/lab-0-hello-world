#include <stdio.h> //принты
#include <stdlib.h> //malloc, free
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

