#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map.h" //map.h для работы функций

char **dedicated_map(int x_height_map, int y_width_map) {          //создаём функцию с x и y размерами карты, функция вернёт указатель на указатель(главный адрес)
    char **map = (char **)malloc(x_height_map * sizeof(char *));        //**map - указатель на указатель на карту
                                                                        //char ** по адресу будет список
                                                                        // Memory ALLOCation занимает(бронирует) определённое количество байтов и возвращает
                                                                        //умножение x строк на sizeof(сколько байт занимает указатель(8 байт))
    if (map == NULL) { 
        printf("ОШИБКА : НЕХВАТКА ПАМЯТИ!!!\n"); //если карта пустая(памяти нет), то возвращаем NULL
        return NULL;
    }

    for (int i = 0; i < x_height_map; i++) {            //цикл по строкам до x координаты чтобы сделать y координаты
        map[i] = (char *)malloc(y_width_map * sizeof(char));        //в map[i] - адрес строки записывается
                                                                        //char * по адресу будет строка
                                                                        // Memory ALLOCation занимает(бронирует) определённое количество байтов и возвращает
                                                                        //умножение y столбцов на sizeof(скок весит символ(1 байт))
        if (map[i] == NULL) {
            printf("ОШИБКА : НЕХВАТКА ПАМЯТИ ПОД СТРОКУ!!!\n");     //если карта пустая(памяти нет), то возвращаем NULL
            for (int j = 0; j < i; j++) {     //памяти не хватило на i строке, освобождаем строки которые успели создать
                free(map[j]);    //освободили память (в строках которые успели забронировать)
            }
            free(map);   //освободили память карты
            return NULL;    //выход, вернули ничего
        }
    }
    return map; //если всё норм то вернули карту(указатель на указатель)
}


void free_map(char **map, int x_height_map) {  //функция для очистки карты //принимаем указатель на указатель и x координаты(высота карты)
    if (map == NULL) {
        return;     //если и так пустая то пропускаем
    }
    for (int i = 0; i < x_height_map; i++) {       //цикл по всем строкам(высота)
        free(map[i]);         //память освободилась в i строке
    }

    free(map);        //освобождаем массив указателей
    printf("Память структуры по адресу %p освобождена\n", (void*)map); //отчёт
}


void random_place(GameMap *g, char sym) {      //функция принимает указатель на коробку карты в памяти, а также символ который мы кладём в карту(костёр/пещера)
    while (1) {         //работает всегда до break
        int x = rand() % ((*g).x_height_map - 2) + 1; //rand выдаёт (от 0 до высоты карты -2) + 1(x никогда не будет равен 0), а также никогда не коснётся стены
        int y = rand() % ((*g).y_width_map - 2) + 1; //rand выдаёт (от 0 до высоты карты -2) + 1(y никогда не будет равен 0), а также никогда не коснётся стены
        if ((*g).net[x][y] == '.') {         //в структуре-коробке сетку на x,y, если в сетке на x,y трава, то можно
            (*g).net[x][y] = sym;                                                                                   //поставить символ
            break;                                                                                                  //и закончить функцию
        }
    }
}


void generate_forest(GameMap *g) {          //генерируем лес
    (*g).x_height_map = rand() % 26 + 5;       //высота от 0 до 25 и весь диапозон сдвигаем на 5, то есть высота от 5 до 30(записываем в x)
    (*g).y_width_map = rand() % 26 + 5;        //ширина от 0 до 25 и весь диапозон сдвигаем на 5, то есть высота от 5 до 30(записываем в y)
    (*g).net = dedicated_map((*g).x_height_map, (*g).y_width_map);     //вызываем функцию для выделения памяти и кидаем туда x,y координаты
                                                                       //и записываем главный адрес в net, в структуру-коробку, заполняем
    for (int i = 0; i < (*g).x_height_map; i++) {                                                                  //цикл по строкам
        for (int j = 0; j < (*g).y_width_map; j++) {                                                               //в котором цикл по столбцам
            if (i == 0 || i == (*g).x_height_map - 1 || j == 0 || j == (*g).y_width_map - 1) { //если i=0 или i=высота-1 или j=0 или j=ширина-1
                                                        //то есть край карты, либо вверх, либо низ, либо лево, либо право
                (*g).net[i][j] = '#';      //забор поставили в этом месте(в сетке)
            } else {        //если в лесу не на краю карты
                (*g).net[i][j] = '.';
            }
        }
    }

    random_place(g, '^'); //место для костра/лагеря появляется в случайной координате
    random_place(g, 'O');  //место для пещерки появляется в случайной координате

    do { //делай сначало
        (*g).hero_xpos = rand() % ((*g).x_height_map - 2) + 1;        //рандом x позиция игрока изначальная чтобы не заспавнился в стенах
        (*g).hero_ypos = rand() % ((*g).y_width_map - 2) + 1;         //рандом y позиция игрока изначальная чтобы не заспавнился в стенах
    } while ((*g).net[(*g).hero_xpos][(*g).hero_ypos] != '.'); //проверяем, не в дереве или камне ли персонаж, не в костре или не в входе в пещеру

    (*g).in_cave = 0;       //мы в лесу(обращаемся к коробке, записываем 0)
    (*g).journey_cards++;        //+1 карта в коробку
    generate_entities(g);
}


void generate_cave(GameMap *g) {                     //генерируем пещеру
    (*g).x_height_map = rand() % 4 + 5;           //высота от 0 до 3, но смещаем диапазон на 5, в итоге от 5 до 8
    (*g).y_width_map = rand() % 4 + 5;            //ширина от 0 до 3, но смещаем диапазон на 5, в итоге от 5 до 8
    (*g).net = dedicated_map((*g).x_height_map, (*g).y_width_map);//обращаемся к функции с определёнными x,y, вводим в сетку

    for (int i = 0; i < (*g).x_height_map; i++) {              //цикл по x меньше высоты
        for (int j = 0; j < (*g).y_width_map; j++) {                  //цикл по y меньше ширины
            if (i == 0 || i == (*g).x_height_map - 1 || j == 0 || j == (*g).y_width_map - 1) {            //если края то
                (*g).net[i][j] = '#';                                                                     //стены(в сетку)
            } else {                        //внутри пещеры
                (*g).net[i][j] = '.';
            }
        }
    }

    random_place(g, 'O');  //выход из пещеры спавнится через функцию

    do { //делаем сначало
        (*g).hero_xpos = rand() % ((*g).x_height_map - 2) + 1;        //рандом x позиция игрока
        (*g).hero_ypos = rand() % ((*g).y_width_map - 2) + 1;         //рандом y позиция игрока
    } while ((*g).net[(*g).hero_xpos][(*g).hero_ypos] != '.');       //проверяем, не в дереве или камне

    (*g).in_cave = 1;       //мы в пещере
    (*g).depth++;        //+1 глубина пещеры
    generate_entities(g);
}


void draw_map(GameMap *g, Player *p, char *last_event, int monster_dmg) {       //вывод карты
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\n");
    
    for (int i = 0; i != (*g).x_height_map; i++) {       //цикл по x
        for (int j = 0; j != (*g).y_width_map; j++) {      //цикл внутри цикла по y
            int idx = find_entity((*g).entities, (*g).entity_count, i, j); //ищем сущность на клетке
            if (i == (*g).hero_xpos && j == (*g).hero_ypos) {
                printf("@ ");                  //рисуем героя 
            } else if (idx != -1) {            //если на клетке живой объект
                printf("%c ", (*g).entities[idx].symbol); //рисуем T, R, + или M
            } else { 
                printf("%c ", (*g).net[i][j]); //иначе рисуем сетку
            }
        }
        printf("\n");
    }

    if ((*g).in_cave == 0) {
        printf("Локация: Лес | Карт пройдено: %d | Глубина: %d\n", (*g).journey_cards, (*g).depth);
    } else {
        printf("Локация: Пещера | Карт пройдено: %d | Глубина: %d\n", (*g).journey_cards, (*g).depth);
    }
    printf("Последнее событие: %s\n", last_event); //вывод последнего события
    if (monster_dmg != 0) {
        printf("Монстер напал на вас и нанёс %d урона.\n", monster_dmg); //если хищник ударил
    }
}



int move_hero(GameMap *g, int dx, int dy) {    //создаём функцию которая принимает указатель коробки, направление по x/y, возвращает 0,1 или 2
    int new_x = (*g).hero_xpos + dx;       //топаем по x высоте
    int new_y = (*g).hero_ypos + dy;       //топаем по y ширине

    if (new_x < 0 || new_x >= (*g).x_height_map || new_y < 0 || new_y >= (*g).y_width_map) {    
        //если новый x < 0(уходит за высоту вверх) или x>=высоты карты(уходит вниз)
        //или новый y < 0(уходит за ширину влево) или y>=ширины карты(уходит за ширину вправо)
        return 0; //незя за карту, возвращаем 0
    }

    if (find_entity((*g).entities, (*g).entity_count, new_x, new_y) != -1) { //если там живое
        return 3; //взаимодействие
    }
    char target = (*g).net[new_x][new_y];
    if (target == '#') { //если забор
        return 0; //нельзя идти
    }

    (*g).hero_xpos = new_x;     //смена координат x героя
    (*g).hero_ypos = new_y;     //смена координат y героя

    if (target == 'O') {         //если вход есть
        return 2;          //возвращаем 2 если есть
    }

    return 1; //обычный шаг по карте, возвращаем 1
}


void adventure(GameMap *g, Player *p, GameTime *t, char item_names[][32]) { //функция, отвечающая за приключение, принимает указатель мира, указатель на коробку игрока и указатель на время
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    if ((*p).stamina <= 0) { //если стамина закончилась
        printf("Силы покидают вас...\n");
        return;
    }
    if ((*t).hour >= 2 && (*t).hour < 8) { //если 2 часа ночи или больше
        printf("Время %d:00. Ночью фермер хочет спать...\n", (*t).hour);
        return;
    }

    (*g).mined_count = 0; //пока добыто 0
    (*g).killed_count = 0; //пока убито 0
    char last_event[128] = "Вы вышли в поход...";
    int monster_dmg = 0; //пока 0 урона

    generate_forest(g); //создаём лес внутри коробки
    int running = 1; //создаём число - флаг работы цикла
    char walk; //создаём символ движения
    while (running == 1) {
        draw_map(g, p, last_event, monster_dmg); //рисуем карту
        printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d | Амулет: %s | Этаж: %d | Время: %d:00\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold, (*p).activate_relic.name, (*g).depth, (*t).hour);
        printf("Действие (W/A/S/D, Q - выход, R = побег): ");

        if (scanf(" %c", &walk) != 1) { //если это не char
            while (getchar() != '\n'); //пропускаем
            continue;
        }

        int dx = 0, dy = 0;
        if (walk == 'w' || walk == 'W') dx = -1;
        else if (walk == 's' || walk == 'S') dx = 1;
        else if (walk == 'a' || walk == 'A') dy = -1;
        else if (walk == 'd' || walk == 'D') dy = 1;
        else if (walk == 'q' || walk == 'Q') {
            if ((*g).in_cave == 0 && (*g).net[(*g).hero_xpos][(*g).hero_ypos] == '^') { //если не в пещере и у костра
                printf("Выход из приключения.\n");
                running = 0;
            } else if ((*g).in_cave == 1) { //если в пещере
                printf("В пещере нельзя выйти из приключения, ищите выход!\n");
                my_pause();
            } else {
                printf("Домой можно только с костром!\n");
                my_pause();
            }
            continue;
        }
        else if (walk == 'r' || walk == 'R') { //побег от проблем
            printf("Убежал от проблем... но потерял что-то одно по дороге...\n");
            int random_slot_lost = rand() % MAX_ITEMS; //число случайное
            if ((*p).inventory[random_slot_lost] > 0) {
                (*p).inventory[random_slot_lost] -= 1; //потеря одного кол-ва
                if ((*p).inventory[random_slot_lost] == 0) {
                    (*p).inventory_id[random_slot_lost] = 0; //если кол-во стало 0, то и айди теперь 0(пусто)
                }
            }
            my_pause();
            running = 0;
            continue;
        }
        else {
            printf("Нет такой команды.\n");
            continue;
        }

        if ((*p).stamina <= 0) { //если стамина закончилась
            printf("Силы покидают вас... \n Спасатели забрали половину золото за спасение.\n");
            (*p).gold = (*p).gold / 2; //золото делится на 2
            running = 0;
            continue;
        }
        int result = move_hero(g, dx, dy); //в result пишем 0, 1 или 2 в зависимости где мы
        if (result == 0) { //не смогли пройти
            strcpy(last_event, "Нет возможности идти: препятствие.");
        } else if (result == 1) { //смогли пройти
            if ((*p).activate_relic.type == relic_ring) {
                (*p).stamina -= 2; //кольцо жадности тратит 2 стамины
            } else {
                (*p).stamina -= 1; //обычная трата стамины
            }
            if ((*p).activate_relic.type == relic_rock) {
                if ((*p).hp < (*p).max_hp) {
                    (*p).hp += 1; //камень тролля восстанавливает 1hp за шаг
                }
            }
            (*p).x = (*g).hero_xpos; //позиция игрока = позиция игрока в gamemap
            (*p).y = (*g).hero_ypos; //позиция игрока = позиция игрока в gamemap
            strcpy(last_event, "Вы сделали шаг.");
            move_monsters(g, p, &monster_dmg); //ход монстров

        } else if (result == 3) { //упёрлись в объект или монстра
        int idx = find_entity((*g).entities, (*g).entity_count, (*g).hero_xpos + dx, (*g).hero_ypos + dy);
        if (idx != -1) {
            interact_entity(g, p, idx, item_names, last_event); //взаимодействуем
            move_monsters(g, p, &monster_dmg); //ход монстров
        }

        } else if (result == 2) { //если вход/выход из пещеры
            if ((*g).in_cave == 0) { //если не в пещере
                free_entities((*g).entities);
                (*g).entities = NULL;
                free_map((*g).net, (*g).x_height_map); //освободили сетку леса
                generate_cave(g); //создали пещеру
                if ((*p).activate_relic.type == relic_boots) {
                    (*p).stamina -= 1; //если сапоги скороходы, то стамина на -1
                }
                else {
                    (*p).stamina -= 5; //обычно стамина -5
                }
                (*t).hour += 1; //время идёт
                if ((*t).hour >= 24) {
                    (*t).hour -= 24;
                    (*t).day += 1;
                }

                int reward = GOLD_CONST * (*g).depth; //создаём число = константе * глубину
                if ((*p).activate_relic.type == relic_ring) {
                    reward = reward * 2; //если кольцо жадности то получаем в 2 раза больше золота
                }
                (*p).gold += reward; //вписываем в счёт коробки игрока
                printf("Вы спустились в пещеру... Глубина: %d\n", (*g).depth);
                my_pause();
                chance_relic(p); //считаем шанс на выпадение реликвии

            } else {
                free_entities((*g).entities);
                (*g).entities = NULL;
                free_map((*g).net, (*g).x_height_map); //освобождаем карту
                generate_forest(g); //создаём лес
                if ((*p).activate_relic.type == relic_boots) {
                    (*p).stamina -= 1; //если сапоги скороходы то стамина -1
                }
                else {
                    (*p).stamina -= 5; //обычно стамина -5
                }
                (*t).hour += 1; //время идёт
                if ((*t).hour >= 24) {
                    (*t).hour -= 24;
                    (*t).day += 1;
                }
                int reward = GOLD_CONST * (*g).depth; //создаём число = константе * глубину
                if ((*p).activate_relic.type == relic_ring) {
                    reward = reward * 2; //если есть кольцо жадности, то получаем золота в два раза больше
                }
                (*p).gold += reward; //вписываем в счёт коробки игрока
                (*g).depth = 0; //глубина 0
                printf("Вы выбрались в новый лес.\n");
                my_pause();
            }

            (*p).x = (*g).hero_xpos; //позиция игрока = позиция игрока в gamemap
            (*p).y = (*g).hero_ypos; //позиция игрока = позиция игрока в gamemap
        }
        if ((*p).hp <= 0) { //если здоровье упало до 0 в бою
            printf("Вы пали в бою. Спасатели унесли вас домой и забрали половину золота...\n");
            (*p).gold /= 2;
            (*p).hp = 10;
            (*t).day += 1;
            (*t).hour = 8;
            running = 0;
        } 
        else if ((*p).stamina <= 0) { //если стамина закончилась
            printf("Силы покидают вас... \n Спасатели забрали половину золото за спасение.\n");
            (*p).gold /= 2; //с коробки игрока в 2 раза меньше золота
            running = 0;
        } else if ((*t).hour >= 2 && (*t).hour < 8) { //если время часов больше 2 ночи и меньше 8 утра, то
            printf("2 часа ночи... уснул... Спасатели забрали половину золота...\n");
            (*p).gold /= 2; //с коробки игрока в 2 раза меньше золота
            running = 0; //теперь ноль
        }
    }

    free_entities((*g).entities);
    (*g).entities = NULL;
    free_map((*g).net, (*g).x_height_map); //освобождаем память сетки
    (*g).net = NULL; //сетка теперь ничего
    printf("Память карты очищена. Возврат в меню.\n");
}

