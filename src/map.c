#include <stdio.h>
#include <stdlib.h>
#include "map.h"

char **dedicated_map(int x_height_map, int y_width_map) {          //создаём функцию с x и y размерами карты, функция вернёт указатель на указатель(главный адрес)
    char **map = (char **)malloc(x_height_map * sizeof(char *));        //**map - внутри адрес, который ведёт на адреса
                                                                        //char ** по адресу будет список
                                                                        // Memory ALLOCation занимает(бронирует) определённое количество байтов и возвращает
                                                                        //умножение x строк на sizeof(сколько байт занимает указатель(8 байт))
    if (map == NULL) { 
        printf("ОШИБКА : НЕХВАТКА ПАМЯТИ!!!\n"); //если памяти нет, то возвращаем NULL
        return NULL;
    }

    for (int i = 0; i < x_height_map; i++) {            //цикл по строкам
        map[i] = (char *)malloc(y_width_map * sizeof(char));        //в map[i] - адрес строки записывается
                                                                        //char * по адресу будет строка
                                                                        // Memory ALLOCation занимает(бронирует) определённое количество байтов и возвращает
                                                                        //умножение y столбцов на sizeof(скок весит символ(1 байт))
        if (map[i] == NULL) {
            printf("ОШИБКА : НЕХВАТКА ПАМЯТИ ПОД СТРОКУ!!!\n");     //если памяти нет, то возвращаем NULL в конце
            for (int j = 0; j < i; j++) {     //памяти не хватило на i строке, освобождаем строки которые успели создать
                free(map[j]);    //свобода памяти!!! (в строках которые успели забронировать)
            }
            free(map);   //свобода карте(память освободилась)
            return NULL;    //выход
        }
    }
    return map; //если всё норм то возврат карты
}


void free_map(char **map, int x_height_map) {  //функция для очистки карты //принимаем главный адрес карты и x строк
    if (map == NULL) {
        return;     //если и так пустая то скип
    }
    for (int i = 0; i < x_height_map; i++) {       //цикл по всем строкам
        free(map[i]);         //память освободилась в i строке
    }
    free(map);        //освобождаем массив указателей
}


void random_place(GameMap *g, char sym) {      //функция принимает указатель на структуру-коробку в памяти, а также символ который мы кладём в карту(костёр/пещера)
    while (1) {         //работает всегда до break
        int x = rand() % ((*g).x_height_map - 2) + 1; //rand выдаёт (от 0 до высоты карты -2) + 1(x никогда не будет равен 0), а также никогда не коснётся стены
        int y = rand() % ((*g).y_width_map - 2) + 1; //rand выдаёт (от 0 до высоты карты -2) + 1(y никогда не будет равен 0), а также никогда не коснётся стены
        if ((*g).net[x][y] == '.') {         //в структуре-коробке открываем (*g).net(чтобы открылось данные, а не ) на x,y, если в сетке на x,y трава, то можно
            (*g).net[x][y] = sym;            //поставить символ
            break;      //и закончить функцию
        }
    }
}


void generate_forest(GameMap *g) {          //генерируем лес
    (*g).x_height_map = rand() % 26 + 5;       //высота от 0 до 25 и весь диапозон сдвигаем на 5, то есть высота от 5 до 30
    (*g).y_width_map = rand() % 26 + 5;        //ширина от 0 до 25 и весь диапозон сдвигаем на 5, то есть высота от 5 до 30
    (*g).net = dedicated_map((*g).x_height_map, (*g).y_width_map);     //вызываем функцию для выделения памяти и кидаем туда x,y координату
                                                                       //и записываем главный адрес в net, в структуру-коробку, заполняем
    for (int i = 0; i < (*g).x_height_map; i++) {     //цикл по строкам
        for (int j = 0; j < (*g).y_width_map; j++) {    //в котором цикл по столбцам
            if (i == 0 || i == (*g).x_height_map - 1 || j == 0 || j == (*g).y_width_map - 1) {    //если i=0 или i=высота-1 или j=0 или j=ширина-1
                                                                                                  //то есть край карты, либо вверх, либо низ, либо лево, либо право
                (*g).net[i][j] = '#';      //забор поставили в этом месте
            } else {        //если в лесу не на краю карты
                int r = rand() % 100;       //rand от 0 до 99
                if (r < 11) (*g).net[i][j] = 'T';         //в случае меньше 11, то дерево
                else if (r < 21) (*g).net[i][j] = 'R';          //если от 11 до 20, то камень
                else (*g).net[i][j] = '.';         //иначе трава спавнится
            }
        }
    }

    random_place(g, '^'); //место для костра/лагеря появляется в случайной координате
    random_place(g, 'O');  //место для пещерки появляется в случайной координате

    do { //делай
        (*g).hero_xpos = rand() % ((*g).x_height_map - 2) + 1;        //рандом x позиция игрока изначальная чтобы не заспавнился в стенах
        (*g).hero_ypos = rand() % ((*g).y_width_map - 2) + 1;         //рандом y позиция игрока изначальная чтобы не заспавнился в стенах
    } while ((*g).net[(*g).hero_xpos][(*g).hero_ypos] != '.');       //проверяем, не в дереве или камне ли персонаж, не в костре или не в входе в пещеру

    (*g).in_cave = 0;       //мы в лесу(обращаемся к коробке)
    (*g).journey_cards++;        //+1 карта
}


void generate_cave(GameMap *g) {                     //генерируем пещеру
    (*g).x_height_map = rand() % 4 + 5;           //высота от 0 до 3, но смещаем диапазон на 5, в итоге от 5 до 8
    (*g).y_width_map = rand() % 4 + 5;            //ширина от 0 до 3, но смещаем диапазон на 5, в итоге от 5 до 8
    (*g).net = dedicated_map((*g).x_height_map, (*g).y_width_map);          //обращаемся к функции с определёнными x,y, вводим в net в коробку в виде значения

    for (int i = 0; i < (*g).x_height_map; i++) {              //цикл по x
        for (int j = 0; j < (*g).y_width_map; j++) {                  //цикл по y
            if (i == 0 || i == (*g).x_height_map - 1 || j == 0 || j == (*g).y_width_map - 1) {            //если края то
                (*g).net[i][j] = '#';                                                                     //стены
            } else {                        //внутри пещеры
                int r = rand() % 100;                      //от 0 до 99
                if (r < 10) (*g).net[i][j] = 'T';                     //если от 0 до 9, то спавн деревьев
                else if (r < 20) (*g).net[i][j] = 'R';                    //если от 10 до 19 спавнится камни
                else (*g).net[i][j] = '.';         //в любых других случаях трава
            }
        }
    }

    random_place(g, 'O');  //выход из пещеры спавнится через функцию

    do { //делаем
        (*g).hero_xpos = rand() % ((*g).x_height_map - 2) + 1;        //рандом x позиция игрока
        (*g).hero_ypos = rand() % ((*g).y_width_map - 2) + 1;         //рандом y позиция игрока
    } while ((*g).net[(*g).hero_xpos][(*g).hero_ypos] != '.');       //проверяем, не в дереве или камне

    (*g).in_cave = 1;       //мы в пещере
    (*g).depth++;        //+1 глубина пещеры
}


void draw_map(GameMap *g, Player *p) {       //вывод карты
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\n");
    
    for (int i = 0; i < (*g).x_height_map; i++) {       //цикл по x
        for (int j = 0; j < (*g).y_width_map; j++) {      //цикл внутри цикла по y
            if (i == (*g).hero_xpos && j == (*g).hero_ypos) {         //если это клетка героя по x,y, 
                                                                      //то рисуем героя поверх карты (координаты героя лежат отдельно)
                                                                      //в саму карту не вписываем @, карта остаётся той же
                printf("@ ");                  //рисуем героя 
            } else { 
                printf("%c ", (*g).net[i][j]); //инако рисуем остальное дерево, камни, костёр/лагер  из таблицы net
            }
        }
        printf("\n");
    }

    if ((*g).in_cave == 0) {
        printf("Локация: Лес\n");
    }
    else {
        printf("Локация: Пещера\n");
    }
    printf("Карт пройдено: %d\n", (*g).journey_cards); //карт пройдено
    printf("Глубина: %d\n", (*g).depth);         //глубина
}


int move_hero(GameMap *g, int dx, int dy) {    //создаём функцию которая принимает указатель коробки, направление по x/y
    int new_x = (*g).hero_xpos + dx;       //топаем по x высоте
    int new_y = (*g).hero_ypos + dy;       //топаем по y ширине

    if (new_x < 0 || new_x >= (*g).x_height_map || new_y < 0 || new_y >= (*g).y_width_map) {    //если новый x < 0(уходит за высоту вверх) или x>=высоты карты(уходит вниз)
                                                                                                //или новый y<0(уходит за ширину влево) или y>=ширины карты(уходит за ширину вправо)
        return 0; //незя за карту, ничего не делаем
    }

    char target = (*g).net[new_x][new_y];      //создаём символ в котором написано что будет на новом шаге из коробки net

    if (target == '#' || target == 'T' || target == 'R') {       //если забор!? дерево!? камень!?
        return 0; //нельзя идти, ничего не делаем
    }

    (*g).hero_xpos = new_x;     //смена координат x героя
    (*g).hero_ypos = new_y;     //смена координат y героя

    if (target == 'O') {         //если вход есть
        return 2;          //возвращаем 2 если есть
    }

    return 1; //обычный шаг по карте
}


void adventure(GameMap *g, Player *p, GameTime *t) { //функция, отвечающая за приключение
    generate_forest(g); //создаём лес внутри коробки
    int running = 1; //создаём число - флаг работы цикла
    char walk; //создаём символ движения
    while (running == 1) {
        draw_map(g, p);
        printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d | Этаж: %d | Время: %d:00\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold, (*g).depth, (*t).hour);
        printf("Действие (W/A/S/D, Q - выход, R = побег): ");

        if (scanf(" %c", &walk) != 1) {
            while (getchar() != '\n');
            continue;
        }

        int dx = 0, dy = 0;
        if (walk == 'w' || walk == 'W') dx = -1;
        else if (walk == 's' || walk == 'S') dx = 1;
        else if (walk == 'a' || walk == 'A') dy = -1;
        else if (walk == 'd' || walk == 'D') dy = 1;
        else if (walk == 'q' || walk == 'Q') {
            if ((*g).in_cave == 0 && (*g).net[(*g).hero_xpos][(*g).hero_ypos] == '^') {
                printf("Выход из приключения.\n");
                running = 0;
            } else if ((*g).in_cave == 1) {
                printf("В пещере нельзя выйти из приключения, ищите выход!\n");
                my_pause();
            } else {
                printf("Домой можно только с костром!\n");
                my_pause();
            }
            continue;
        }
        else if (walk == 'r' || walk == 'R') {
            printf("Убежал от проблем... но потерял что-то одно по дороге...\n");
            int random_slot_lost = rand() % MAX_ITEMS;
            if ((*p).inventory[random_slot_lost] > 0) {
                (*p).inventory[random_slot_lost] -= 1;
                if ((*p).inventory[random_slot_lost] == 0) {
                    (*p).inventory_id[random_slot_lost] = 0;
                }
            }
            my_pause();
            running = 0;
            continue;
        }
        else {
            printf("Не знаю такой команды.\n");
            continue;
        }

        if ((*p).stamina <= 0) { //проверка на стамину
            printf("Силы покидают вас... \n Спасатели забрали половину золото за спасение.\n");
            (*p).gold /= 2;
            running = 0;
            continue;
        }
        int result = move_hero(g, dx, dy);
        if (result == 0) {
            printf("Нет возможности идти: препятствие.\n");
        } else if (result == 1) {
            (*p).stamina -= 1; //трата стамины
            (*p).x = (*g).hero_xpos;
            (*p).y = (*g).hero_ypos;
        } else if (result == 2) {
            if ((*g).in_cave == 0) {
                free_map((*g).net, (*g).x_height_map);
                generate_cave(g);
                (*p).stamina -= 5; //трата стамины
                (*t).hour += 1;
                if ((*t).hour >= 24) {
                    (*t).hour -= 24;
                    (*t).day += 1;
                }
                (*p).gold += GOLD_CONST * (*g).depth;
                printf("Вы спустились в пещеру... Глубина: %d\n", (*g).depth);
                my_pause();
            } else {
                free_map((*g).net, (*g).x_height_map);
                generate_forest(g);
                (*p).stamina -= 5;
                (*t).hour += 1;
                if ((*t).hour >= 24) {
                    (*t).hour -= 24;
                    (*t).day += 1;
                }
                (*p).gold += GOLD_CONST * (*g).depth;
                (*g).depth = 0;
                printf("Вы выбрались в новый лес.\n");
                my_pause();
            }

            (*p).x = (*g).hero_xpos;
            (*p).y = (*g).hero_ypos;
        }

        if ((*p).stamina <= 0) {
            printf("Силы покидают вас... \n Спасатели забрали половину золото за спасение.\n");
            (*p).gold /= 2;
            running = 0;
        } else if ((*t).hour >= 2 && (*t).hour < 8) {
            printf("2 часа ночи... уснул... Спасатели забрали половину золота...\n");
            (*p).gold /= 2;
            running = 0;
        }
    }

    free_map((*g).net, (*g).x_height_map);
    (*g).net = NULL;
    printf("Память карты очищена. Возврат в меню.\n");
}

