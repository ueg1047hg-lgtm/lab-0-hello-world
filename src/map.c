#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map.h" //map.h для работы функций
#include <time.h> //реальное время

char **dedicated_map(int x_height_map, int y_width_map) { //создаём функцию с x и y размерами карты(успех = указатель на указатель(главный адрес), провал = NULL)
    //принимает x,y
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


void free_map(char **map, int x_height_map) {  //функция для очистки карты 
    //принимаем указатель на указатель и x координаты(высота карты)
    if (map == NULL) {
        return;     //если и так пустая то пропускаем
    }
    for (int i = 0; i < x_height_map; i++) {       //цикл по всем строкам(высота)
        free(map[i]);         //память освободилась в i строке
    }

    free(map);        //освобождаем массив указателей
    printf("Память структуры по адресу %p освобождена\n", (void*)map); //отчёт
}


void random_place(GameMap *g, char sym) { //ставит случайный символ в случайное место
    //принимает коробку карты, символ который мы кладём в карту(костёр/пещера)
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
    //принимаем коробку мира
    (*g).x_height_map = rand() % 16 + 5;       //высота от 0 до 15 и весь диапозон сдвигаем на 5, то есть высота от 5 до 20(записываем в x)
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
    //принимает коробку мира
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
    //принимает коробку мира, игрока, последнее событие, урон моба
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\n");
    
    for (int i = 0; i != (*g).x_height_map; i++) {       //цикл по x
        for (int j = 0; j != (*g).y_width_map; j++) {      //цикл внутри цикла по y
            int idx = find_entity((*g).entities, (*g).entity_count, i, j); //ищем сущность на клетке

            //ANSI escape-последовательность для управления цветом и прочим
            //пример: \033[2;32m
            //     \033[     - начало последовательности
            //     2         - тусклость
            //     32        - цвет текста(зелёный)
            //     m         - конец последовательности

            if (i == (*g).hero_xpos && j == (*g).hero_ypos) {
                printf("\033[94m@ \033[0m"); //                                                 \033[94m - синий (герой) 
            } else if (idx != -1) {            //если на клетке живой объект
                char sym = (*g).entities[idx].symbol; //сущность
                if (sym == 'M') { //если монстр
                    printf("\033[91mM \033[0m"); //                                             \033[91m - красный (монстр)
                } else if (sym == '+') { //если целебный куст
                    printf("\033[32m+ \033[0m"); //                                             \033[32m - зелёный (целебный куст)
                } else if (sym == 'T') { // если дерево
                    printf("\033[33mT \033[0m"); //                                             \033[33m - коричневый (дерево)
                } else { //иначе если ничего из этого
                    printf("\033[90mR \033[0m"); //                                             \033[90m - серый (камень)
                }
            } else { 
                char cell = (*g).net[i][j]; //берём сетку
                if (cell == '#') { //если это границы
                    printf("\033[35m# \033[0m"); //                                             \033[35m - фиолетовый (границы)
                } else if (cell == '^') { //если костёр
                    printf("\033[93m^ \033[0m"); //                                             \033[93m - жёлтый (костёр)
                } else if (cell == 'O') { //если вход/выход из пещеры
                    printf("\033[97mO \033[0m"); //                                             \033[97m - белый (вход в пещеру)
                } else {
                    printf("\033[2;32m. \033[0m"); //                                           \033[2;32m - зелёный (трава)
                }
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


int move_hero(GameMap *g, int dx, int dy) {    //возвращает 0 = (нельзя идти), 1 = (шаг по карте), 2 = (смена локации), 3 = (взаимодействие с живым)
    //принимает коробку мира, x, y,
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


void change_location(GameMap *g, Player *p, GameTime *t, time_t *floor_start) { // переход между лесом и пещерой
    //принимаем карту мира, игрока, игровое время, начало этажа
    int elapsed = (int)difftime(time(NULL), *floor_start); //сколько сек. потратили на этаж
    if ((*p).stats.min_floor_time == -1 || elapsed < (*p).stats.min_floor_time) { //если 1 этаж или новый рекорд
        (*p).stats.min_floor_time = elapsed; //записываем рекорд скорости этажа
    }

    free_entities((*g).entities); // вызываем функцию по очистке существ
    (*g).entities = NULL;
    free_map((*g).net, (*g).x_height_map); // вызываем функцию по очистке карты

    if ((*g).in_cave == 0) { // если были в лесу, то спускаемся в пещеру
        generate_cave(g); //вызываем функцию генерировать пещеру
    } else { // если были в пещере, то выходим в лес
        generate_forest(g); //вызываем функцию генерировать лес
    }

    *floor_start = time(NULL); //запуск таймер для нового этажа

    if ((*p).activate_relic.type == relic_boots) { // сапоги-скороходы тратят 1 стамину
        (*p).stamina -= 1;
    } else { // обычный переход тратит 5 стамины
        (*p).stamina -= 5;
    }

    (*t).hour += 1; // время +1 час
    if ((*t).hour >= 24) {
        (*t).hour -= 24;
        (*t).day += 1;
    }

    int reward = GOLD_CONST * (*g).depth; // награда = конст_золото * глубину
    if ((*p).activate_relic.type == relic_ring) { // кольцо жадности делает золото x2
        reward = reward * 2;
    }
    (*p).gold += reward;

    if ((*g).in_cave == 1) { // если спустились в пещеру
        if ((*g).depth > (*p).stats.max_depth) { //если спустились глубже прежнего рекорда
            (*p).stats.max_depth = (*g).depth; //записываем макс. глубину в стату
        }
        printf("Вы спустились в пещеру... Глубина: %d\n", (*g).depth);
        my_pause();
        chance_relic(p); // функция шанс найти реликвию
    } else { // если выбрались в лес
        (*g).depth = 0;
        printf("Вы выбрались в новый лес.\n");
        my_pause();
    }

    (*p).x = (*g).hero_xpos; // обновили координаты в коробке перса x
    (*p).y = (*g).hero_ypos; // обновили координаты в коробке перса y
}


int check_end_adventure(Player *p, GameTime *t) { // проверка конца приключения(1 = умер/стамина/ночь, 0 = всё норм)
    //принимаем игрока и игровое время
    if (0 >= (*p).hp) { // если 0 >= hp
        printf("Вы пали в бою. Спасатели унесли вас домой и забрали половину золота...\n");
        (*p).gold /= 2;
        (*p).hp = 10;
        (*t).day += 1;
        (*t).hour = 8;
        sleep();
        my_pause();
        return 1;
    }
    if (0 >= (*p).stamina) { // если стамина закончилась
        printf("Силы покидают вас... \n Спасатели забрали половину золота за спасение.\n");
        (*p).gold /= 2;
        (*t).day += 1;
        (*t).hour = 8;
        sleep();
        my_pause();
        return 1;
    }
    if ((*t).hour >= 2 && 8 > (*t).hour) { // если ночь от 2 до 8
        printf("Ночь... уснул... Спасатели забрали половину золота...\n");
        (*p).gold /= 2;
        sleep();
        my_pause();
        return 1;
    }
    return 0; // если всё норм, приключение продолжается
}


void save_adventure_diary(GameMap *g, Player *p, GameTime *t) { // запись итогов похода в diary.txt
    //принимаем карту мира, игрока, игровое время
    FILE *file = fopen("diary.txt", "a"); // открываем дневник в режиме дозаписи
    if (file != NULL) { //если файл не пустой
        fprintf(file, "Итоги приключения (День %d, %d:00):\n", (*t).day, (*t).hour);
        fprintf(file, "Фермер: %s | Добыто ресурсов: %d | Побеждено монстров: %d\n\n", (*p).name, (*g).mined_count, (*g).killed_count);
        fclose(file); //закрыли файл
        printf("Итоги похода записаны в дневник.\n");
    }
}


int exit_or_escape(GameMap *g, Player *p, char walk) { // выход или побег(1 = норм, 0 = побег из приключения)
    //принимаем карту мира, игрока, ход
    if (walk == 'q' || walk == 'Q') { //если q
        if ((*g).in_cave == 0 && (*g).net[(*g).hero_xpos][(*g).hero_ypos] == '^') { //проверка не в пещере и на костре
            printf("Выход из приключения.\n");
            return 0;
        }
        if ((*g).in_cave == 1) {
            printf("В пещере нельзя выйти из приключения, ищи выход.\n");
        } else {
            printf("Домой можно только с костром.\n");
        }
        my_pause();
        return 1; //продолжаем приключение
    }

    if (walk == 'r' || walk == 'R') { //побег
        printf("Убежал от проблем... но потерял что-то одно по дороге...\n");
        int slot = rand() % MAX_ITEMS;
        if ((*p).inventory[slot] > 0) {
            (*p).inventory[slot] -= 1;
            if ((*p).inventory[slot] == 0) {
                (*p).inventory_id[slot] = 0; //потеряли какой то предмет
            }
        }
        my_pause();
        return 0;
    }
    return 1; //продолжаем приключение
}


void process_step(GameMap *g, Player *p, GameTime *t, int dx, int dy, char (*item_names)[32], char *last_event, int *monster_dmg, time_t *floor_start) { // обработка шага
    //принимаем карту мира, игрока, игровое время, x, y, предметы, последнее событие, урон монстра, время этажа начала
    int result = move_hero(g, dx, dy); //вызываем функцию движения героя

    if (result == 0) { // нельзя идти
        strcpy(last_event, "Нет возможности идти: препятствие.");
    } else if (result == 1) { // шаг
        if ((*p).activate_relic.type == relic_ring) { //если кольцо жадности, то тратится 2 стамины
            (*p).stamina -= 2;
        } else {
            (*p).stamina -= 1; //иначе -1
        }
        if ((*p).activate_relic.type == relic_rock && (*p).max_hp > (*p).hp) { //если камень тролля и макс хп > хп
            (*p).hp += 1; //хп+1
        }
        (*p).stats.steps++; // +1 к шагам стате героя
        (*p).x = (*g).hero_xpos; //обновляем координаты игрока x
        (*p).y = (*g).hero_ypos; //обновляем координаты игрока y
        strcpy(last_event, "Вы сделали шаг.");
        move_monsters(g, p, monster_dmg); // функция ход монстров
    } else if (result == 3) { // взаимодействие с живым
        int idx = find_entity((*g).entities, (*g).entity_count, (*g).hero_xpos + dx, (*g).hero_ypos + dy); //функция, находим сущность
        if (idx != -1) { //если не пустая клетка
            interact_entity(g, p, idx, item_names, last_event); //функция взаимодействия с entity
            move_monsters(g, p, monster_dmg); //функция с ходом моба
        }
    } else if (result == 2) { // смена локации
        change_location(g, p, t, floor_start); //функция смены локации
    }
}


void adventure(GameMap *g, Player *p, GameTime *t, char (*item_names)[32]) { // приключение
    //принимаем карту мира, игрока, игровое время, предметы
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    if (0 >= (*p).stamina) {
        printf("Силы покидают вас...\n");
        return;
    }
    if ((*t).hour >= 2 && 8 > (*t).hour) {
        printf("Время %d:00. Ночью пора спать...\n", (*t).hour);
        return;
    }
    //сброс всего до 0
    (*g).journey_cards = 0;
    (*g).depth = 0;
    (*g).mined_count = 0;
    (*g).killed_count = 0;
    char last_event[128] = "Вы вышли в поход...";
    int monster_dmg = 0; //дамаг моба пока 0

    generate_forest(g); //создаём лес
    time_t floor_start = time(NULL); //таймер начала этажа
    int running = 1; //пока идём
    char walk; //для ввода

    while (running == 1) {
        draw_map(g, p, last_event, monster_dmg); //функция рисуем карту
        int total_atk = (*p).attack; //получаем атаку
        int total_def = (*p).defense; //получаем защиту
        for (int i = 0; MAX_ITEMS > i; i++) { //перебираем инвентарь в поисках мотыги и рюкзака
            if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 4) total_atk += 3;
            if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 9) total_def += 2;
        }
        printf("Урон: %d | Броня: %d\n", total_atk, total_def); //выводим урон и броню

        printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d | Амулет: %s | Этаж: %d | Время: %d:00\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold, (*p).activate_relic.name, (*g).depth, (*t).hour);
        printf("Действие (W/A/S/D, Q - выход, R = побег): ");

        if (scanf(" %c", &walk) != 1) {
            while (getchar() != '\n');
            continue; //защита
        }

        if (walk == 'q' || walk == 'Q' || walk == 'r' || walk == 'R') { //если вввели q или r
            running = exit_or_escape(g, p, walk); //функция по выходу
            continue;
        }

        int dx = 0, dy = 0; //вводим движение
        if (walk == 'w' || walk == 'W') dx = -1;
        else if (walk == 's' || walk == 'S') dx = 1;
        else if (walk == 'a' || walk == 'A') dy = -1;
        else if (walk == 'd' || walk == 'D') dy = 1;
        else {
            printf("Нет такой команды.\n");
            continue;
        }

        process_step(g, p, t, dx, dy, item_names, last_event, &monster_dmg, &floor_start); //функция, обрабатываем шаг
        if (check_end_adventure(p, t) == 1) { //проверка всё ли норм с условиями путешествия
            running = 0; //всё плохо, приключению приходит конец
        }
    }

    save_adventure_diary(g, p, t); //фукнция сохраняем в дневник
    free_entities((*g).entities); //функция очистка сущностей
    (*g).entities = NULL;
    free_map((*g).net, (*g).x_height_map); //освобождаем карту
    (*g).net = NULL;
    printf("Память карты очищена. Возврат в меню.\n");
}


