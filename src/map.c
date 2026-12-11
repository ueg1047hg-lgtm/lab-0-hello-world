#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map.h" //коробка карты и объявления функций
#include <time.h> //реальное время

char **dedicated_map(int x_height_map, int y_width_map) { //выделяем память под карту: x строк и y столбцов (успех = адрес, провал = NULL)
    //принимает x и y, то есть высоту и ширину
    char **map = (char **)malloc(x_height_map * sizeof(char *));        //**map - указатель на указатель на карту
                                                                        //char ** по адресу будет список строк
                                                                        //malloc бронирует память и возвращает адрес
                                                                        //умножаем x строк на sizeof(указателя), обычно 8 байт
    if (map == NULL) { 
        printf("ОШИБКА : НЕХВАТКА ПАМЯТИ!!!\n"); //память не дали, отдаём NULL
        return NULL;
    }

    for (int i = 0; i < x_height_map; i++) {            //идём по строкам, чтобы создать y столбцов
        map[i] = (char *)malloc(y_width_map * sizeof(char));        //в map[i] кладём адрес строки
                                                                        //char * по адресу будет строка
                                                                        //malloc опять бронирует память и отдаёт адрес
                                                                        //умножаем y столбцов на sizeof(символа), это 1 байт
        if (map[i] == NULL) {
            printf("ОШИБКА : НЕХВАТКА ПАМЯТИ ПОД СТРОКУ!!!\n");     //на строку памяти не хватило
            for (int j = 0; j < i; j++) {     //освобождаем строки, которые успели создать
                free(map[j]);    //чистим каждую готовую строку
            }
            free(map);   //чистим сам массив указателей
            return NULL;    //выходим ни с чем
        }
    }
    return map; //всё нормально, отдаём карту
}


void free_map(char **map, int x_height_map) {  //чистим карту 
    //принимаем указатель на указатель и высоту карты
    if (map == NULL) {
        return;     //если и так пусто, нечего чистить
    }
    for (int i = 0; i < x_height_map; i++) {       //проходим по всем строкам
        free(map[i]);         //освобождаем строку
    }

    free(map);        //освобождаем массив указателей
    printf("Память структуры по адресу %p освобождена\n", (void*)map); //отчитываемся
}


void random_place(GameMap *g, char sym) { //ставит случайный символ в случайное место
    //принимает коробку карты и символ, который кладём (костёр или пещера)
    while (1) {         //крутимся, пока не найдём место
        int x = rand() % ((*g).x_height_map - 2) + 1; //x от 1 до высоты-2, стены не трогаем
        int y = rand() % ((*g).y_width_map - 2) + 1; //y от 1 до ширины-2, стены тоже не трогаем
        if ((*g).net[x][y] == '.') {         //если в сетке на этом месте трава
            (*g).net[x][y] = sym;                                                                                   //ставим символ
            break;                                                                                                  //и выходим
        }
    }
}


void generate_forest(GameMap *g) {          //генерируем лес
    //принимаем коробку мира
    (*g).x_height_map = rand() % 16 + 5;       //высота от 5 до 20, просто сдвигаем диапазон на 5
    (*g).y_width_map = rand() % 26 + 5;        //ширина от 5 до 30, тоже сдвиг на 5
    (*g).net = dedicated_map((*g).x_height_map, (*g).y_width_map);     //берём память под сетку и кладём адрес в net
                                                                       //прямо в коробку мира
    for (int i = 0; i < (*g).x_height_map; i++) {                                                                  //идём по строкам
        for (int j = 0; j < (*g).y_width_map; j++) {                                                               //а внутри по столбцам
            if (i == 0 || i == (*g).x_height_map - 1 || j == 0 || j == (*g).y_width_map - 1) { //если это самый край
                                                        //сверху, снизу, слева или справа
                (*g).net[i][j] = '#';      //ставим забор
            } else {        //внутри леса
                (*g).net[i][j] = '.';
            }
        }
    }

    random_place(g, '^'); //костёр/лагерь появляется в случайном месте
    random_place(g, 'O');  //вход в пещеру тоже

    do { //делаем сначало
        (*g).hero_xpos = rand() % ((*g).x_height_map - 2) + 1;        //случайная стартовая x героя, чтобы не в стене
        (*g).hero_ypos = rand() % ((*g).y_width_map - 2) + 1;         //случайная стартовая y героя, тоже не в стене
    } while ((*g).net[(*g).hero_xpos][(*g).hero_ypos] != '.'); //проверяем, что не дерево, не камень, не костёр и не пещера

    (*g).in_cave = 0;       //мы в лесу, пишем 0 в коробку
    (*g).journey_cards++;        //плюс одна карта в коробку
    generate_entities(g);
}


void generate_cave(GameMap *g) {                     //генерируем пещеру
    //принимаем коробку мира
    (*g).x_height_map = rand() % 4 + 5;           //высота от 5 до 8
    (*g).y_width_map = rand() % 4 + 5;            //ширина от 5 до 8
    (*g).net = dedicated_map((*g).x_height_map, (*g).y_width_map);//выделяем память под сетку с такими размерами

    for (int i = 0; i < (*g).x_height_map; i++) {              //цикл по x
        for (int j = 0; j < (*g).y_width_map; j++) {                  //цикл по y
            if (i == 0 || i == (*g).x_height_map - 1 || j == 0 || j == (*g).y_width_map - 1) {            //если край
                (*g).net[i][j] = '#';                                                                     //ставим стену
            } else {                        //внутри пещеры
                (*g).net[i][j] = '.';
            }
        }
    }

    random_place(g, 'O');  //выход из пещеры спавним через функцию

    do { //делаем сначала
        (*g).hero_xpos = rand() % ((*g).x_height_map - 2) + 1;        //случайная x героя
        (*g).hero_ypos = rand() % ((*g).y_width_map - 2) + 1;         //случайная y героя
    } while ((*g).net[(*g).hero_xpos][(*g).hero_ypos] != '.');       //проверяем, что не в дереве или камне

    (*g).in_cave = 1;       //мы в пещере
    (*g).depth++;        //глубина плюс один
    generate_entities(g);
}


void draw_map(GameMap *g, Player *p, char *last_event, int monster_dmg) {       //рисуем карту на экране
    //принимает коробку мира, игрока, последнее событие и урон моба
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\n");
    
    for (int i = 0; i != (*g).x_height_map; i++) {       //цикл по x
        for (int j = 0; j != (*g).y_width_map; j++) {      //внутри цикл по y
            int idx = find_entity((*g).entities, (*g).entity_count, i, j); //ищем, есть ли на клетке сущность

            //ANSI escape-последовательность рулит цветом
            //пример: \033[2;32m
            //     \033[     - начало последовательности
            //     2         - тусклость
            //     32        - цвет текста(зелёный)
            //     m         - конец последовательности

            if (i == (*g).hero_xpos && j == (*g).hero_ypos) {
                printf("\033[94m@ \033[0m"); //                                                 \033[94m - синий (герой) 
            } else if (idx != -1) {            //на клетке кто-то живой
                char sym = (*g).entities[idx].symbol; //берём символ сущности
                if (sym == 'M') { //монстр
                    printf("\033[91mM \033[0m"); //                                             \033[91m - красный (монстр)
                } else if (sym == '+') { //целебный куст
                    printf("\033[32m+ \033[0m"); //                                             \033[32m - зелёный (целебный куст)
                } else if (sym == 'T') { //дерево
                    printf("\033[33mT \033[0m"); //                                             \033[33m - коричневый (дерево)
                } else { //остался камень
                    printf("\033[90mR \033[0m"); //                                             \033[90m - серый (камень)
                }
            } else { 
                char cell = (*g).net[i][j]; //смотрим в сетку
                if (cell == '#') { //граница
                    printf("\033[35m# \033[0m"); //                                             \033[35m - фиолетовый (границы)
                } else if (cell == '^') { //костёр
                    printf("\033[93m^ \033[0m"); //                                             \033[93m - жёлтый (костёр)
                } else if (cell == 'O') { //вход или выход пещеры
                    printf("\033[97mO \033[0m"); //                                             \033[97m - белый (вход в пещеру)
                } else {
                    printf("\033[2;32m. \033[0m"); //                                           \033[2;32m - зелёный (трава)
                }
            }
        }
        printf("\n");
    }

    if ((*g).in_cave == 0) {
        printf("Локация: \033[32mЛес\033[0m | Карт пройдено: %d | Глубина: %d\n", (*g).journey_cards, (*g).depth);
        //               \033[32m\033[0m - зелёный
    } else {
        printf("Локация: \033[90mПещера\033[0m | Карт пройдено: %d | Глубина: %d\n", (*g).journey_cards, (*g).depth);
        //               \033[90m\033[0m - серый
    }
    printf("Последнее событие: %s\n", last_event); //выводим последнее событие

    if (monster_dmg != 0) {
        printf("Монстер напал на вас и нанёс %d урона.\n", monster_dmg); //если хищник успел ударить
    }
}


int move_hero(GameMap *g, int dx, int dy) {    //возвращает 0 = нельзя идти, 1 = шаг, 2 = смена локации, 3 = взаимодействие
    //принимает коробку мира, смещение по x и по y
    int new_x = (*g).hero_xpos + dx;       //новый x героя
    int new_y = (*g).hero_ypos + dy;       //новый y героя

    if (new_x < 0 || new_x >= (*g).x_height_map || new_y < 0 || new_y >= (*g).y_width_map) {    
        //если новый x ушёл за верх или низ, а y за лево или право
        return 0; //за карту нельзя, возвращаем 0
    }

    if (find_entity((*g).entities, (*g).entity_count, new_x, new_y) != -1) { //на клетке кто-то живой
        return 3; //значит будет взаимодействие
    }
    char target = (*g).net[new_x][new_y];
    if (target == '#') { //упёрлись в забор
        return 0; //идти нельзя
    }

    (*g).hero_xpos = new_x;     //двигаем героя по x
    (*g).hero_ypos = new_y;     //и по y

    if (target == 'O') {         //нашли вход в пещеру
        return 2;          //возвращаем 2, значит меняем локацию
    }

    return 1; //обычный шаг, возвращаем 1
}


void change_location(GameMap *g, Player *p, GameTime *t, time_t *floor_start) { //переход между лесом и пещерой
    //принимаем карту мира, игрока, игровое время и время начала этажа
    int elapsed = (int)difftime(time(NULL), *floor_start); //сколько секунд потратили на этаж
    if ((*p).stats.min_floor_time == -1 || elapsed < (*p).stats.min_floor_time) { //первый этаж или новый рекорд
        (*p).stats.min_floor_time = elapsed; //записываем рекорд скорости этажа
    }

    free_entities((*g).entities); //чистим всех существ
    (*g).entities = NULL;
    free_map((*g).net, (*g).x_height_map); //чистим старую карту

    if ((*g).in_cave == 0) { //были в лесу, значит спускаемся в пещеру
        generate_cave(g); //генерируем пещеру
    } else { //были в пещере, значит выбираемся в лес
        generate_forest(g); //генерируем лес
    }

    *floor_start = time(NULL); //запускаем таймер нового этажа

    if ((*p).activate_relic.type == relic_boots) { //сапоги-скороходы тратят всего 1 стамину
        (*p).stamina -= 1;
    } else { //обычный переход тратит 5
        (*p).stamina -= 5;
    }

    (*t).hour += 1; //время плюс час
    if ((*t).hour >= 24) {
        (*t).hour -= 24;
        (*t).day += 1;
    }

    int reward = GOLD_CONST * (*g).depth; //награда = константа золота умножить на глубину
    if ((*p).activate_relic.type == relic_ring) { //кольцо жадности удваивает золото
        reward = reward * 2;
    }
    (*p).gold += reward;

    if ((*g).in_cave == 1) { //спустились в пещеру
        if ((*g).depth > (*p).stats.max_depth) { //спустились глубже прежнего рекорда
            (*p).stats.max_depth = (*g).depth; //записываем новую максимальную глубину
        }
        printf("Вы спустились в пещеру... Глубина: %d\n", (*g).depth);
        my_pause();
        chance_relic(p); //проверяем шанс найти реликвию
    } else { //выбрались в лес
        (*g).depth = 0;
        printf("Вы выбрались в новый лес.\n");
        my_pause();
    }

    (*p).x = (*g).hero_xpos; //обновляем координату x в коробке игрока
    (*p).y = (*g).hero_ypos; //и координату y
}


int check_end_adventure(Player *p, GameTime *t) { //проверяем конец приключения: 1 = пора домой, 0 = идём дальше
    //принимает игрока и игровое время
    if ((*p).hp <= 0) { //здоровье кончилось
        printf("Вы пали в бою. Спасатели унесли вас домой и забрали половину золота...\n");
        (*p).gold /= 2;
        (*p).hp = 10;
        (*t).day += 1;
        (*t).hour = 8;
        sleep();
        my_pause();
        return 1;
    }

    if ((*p).stamina <= 0) { //выносливость на нуле
        printf("Силы покидают вас... \n Спасатели забрали половину золота за спасение.\n");
        (*p).gold /= 2;
        (*t).day += 1;
        (*t).hour = 8;
        sleep();
        my_pause();
        return 1;
    }

    if ((*t).hour >= 2 && (*t).hour < 8) { //ночь с 2 до 8
        printf("Ночь... уснул... Спасатели забрали половину золота...\n");
        (*p).gold /= 2;
        sleep();
        my_pause();
        return 1;
    }
    return 0; //всё нормально, приключение продолжается
}


void save_adventure_diary(GameMap *g, Player *p, GameTime *t) { //записываем итоги похода в diary.txt
    //принимает карту мира, игрока и игровое время
    FILE *file = fopen("diary.txt", "a"); //открываем дневник в режиме дозаписи
    if (file != NULL) { //файл открылся
        fprintf(file, "Итоги приключения (День %d, %d:00):\n", (*t).day, (*t).hour);
        fprintf(file, "Фермер: %s | Добыто ресурсов: %d | Побеждено монстров: %d\n\n", (*p).name, (*g).mined_count, (*g).killed_count);
        fclose(file); //закрыли файл
        printf("Итоги похода записаны в дневник.\n");
    }
}


int exit_or_escape(GameMap *g, Player *p, char walk) { //выход или побег: 1 = идём дальше, 0 = выходим из приключения
    //принимает карту мира, игрока и нажатую клавишу
    if (walk == 'q' || walk == 'Q') { //нажали q
        if ((*g).in_cave == 0 && (*g).net[(*g).hero_xpos][(*g).hero_ypos] == '^') { //не в пещере и стоим на костре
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

    if (walk == 'r' || walk == 'R') { //нажали r, значит бежим
        printf("Убежал от проблем... но потерял что-то одно по дороге...\n");
        int slot = rand() % MAX_ITEMS;
        if ((*p).inventory[slot] > 0) {
            (*p).inventory[slot] -= 1;
            if ((*p).inventory[slot] == 0) {
                (*p).inventory_id[slot] = 0; //потеряли предмет из слота
            }
        }
        my_pause();
        return 0;
    }
    return 1; //продолжаем приключение
}


void process_step(GameMap *g, Player *p, GameTime *t, int dx, int dy, char (*item_names)[32], char *last_event, int *monster_dmg, time_t *floor_start) { //обрабатываем шаг
    //принимает карту мира, игрока, время, смещения, предметы, последнее событие, урон монстра и начало этажа
    int result = move_hero(g, dx, dy); //пробуем сдвинуть героя

    if (result == 0) { //идти нельзя
        strcpy(last_event, "Нет возможности идти: препятствие.");
    } else if (result == 1) { //обычный шаг
        if ((*p).activate_relic.type == relic_ring) { //кольцо жадности кушает 2 стамины
            (*p).stamina -= 2;
        } else {
            (*p).stamina -= 1; //иначе одну
        }

        if ((*p).activate_relic.type == relic_rock && (*p).max_hp > (*p).hp) { //камень тролля и здоровье не полное
            (*p).hp += 1; //подлечиваем на единичку
        }
        (*p).stats.steps++; //плюс шаг в стату
        (*p).x = (*g).hero_xpos; //обновляем x игрока
        (*p).y = (*g).hero_ypos; //обновляем y игрока
        strcpy(last_event, "Вы сделали шаг.");
        move_monsters(g, p, monster_dmg); //теперь ходят монстры
    } else if (result == 3) { //взаимодействие с живым
        int idx = find_entity((*g).entities, (*g).entity_count, (*g).hero_xpos + dx, (*g).hero_ypos + dy); //ищем сущность
        if (idx != -1) { //клетка не пустая
            interact_entity(g, p, idx, item_names, last_event); //взаимодействуем
            move_monsters(g, p, monster_dmg); //и даём монстрам походить
        }
    } else if (result == 2) { //смена локации
        change_location(g, p, t, floor_start); //переходим в лес или пещеру
    }
}


void adventure(GameMap *g, Player *p, GameTime *t, char (*item_names)[32]) { //сам поход
    //принимает карту мира, игрока, игровое время и предметы
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    if ((*p).stamina <= 0) {
        printf("Силы покидают вас...\n");
        return;
    }

    if ((*t).hour >= 2 && (*t).hour < 8) {
        printf("Время %d:00. Ночью пора спать...\n", (*t).hour);
        return;
    }
    //сбрасываем всё до нуля
    (*g).journey_cards = 0;
    (*g).depth = 0;
    (*g).mined_count = 0;
    (*g).killed_count = 0;
    char last_event[128] = "Вы вышли в поход...";
    int monster_dmg = 0; //дамаг моба пока 0

    generate_forest(g); //создаём лес
    time_t floor_start = time(NULL); //запускаем таймер начала этажа
    int running = 1; //пока идём
    char walk; //сюда кладём ввод

    while (running == 1) {
        draw_map(g, p, last_event, monster_dmg); //рисуем карту
        int total_atk = (*p).attack; //получаем атаку
        int total_def = (*p).defense; //получаем защиту
        for (int i = 0; i < MAX_ITEMS; i++) { //перебираем инвентарь в поисках мотыги и рюкзака
            if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 4) total_atk += 3;

            if ((*p).inventory[i] > 0 && (*p).inventory_id[i] == 9) total_def += 2;
        }
        printf("Урон: \033[94m%d\033[0m | Броня: \033[94m%d\033[0m\n\n", total_atk, total_def); //выводим урон и броню
        //        \033[94m\033[0m - синий    

        printf("HP: \033[91m%d/%d\033[0m | Выносливость: \033[92m%d/%d\033[0m | Золото: \033[93m%d\033[0m | Амулет: \033[95m%s\033[0m | Этаж: %d | Время: %d:00\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold, (*p).activate_relic.name, (*g).depth, (*t).hour);
        //         \033[91m\033[0m - красный              \033[92m\033[0m - светло-зелёный     \033[93m\033[0m - жёлтый     \033[95m%s\033[0m - ярко-пурпурный
        printf("Действие (W/A/S/D, Q - выход, R = побег): ");

        if (scanf(" %c", &walk) != 1) {
            while (getchar() != '\n');
            continue; //защита
        }

        if (walk == 'q' || walk == 'Q' || walk == 'r' || walk == 'R') { //нажали q или r
            running = exit_or_escape(g, p, walk); //пробуем выйти или сбежать
            continue;
        }

        int dx = 0, dy = 0; //сюда кладём движение
        if (walk == 'w' || walk == 'W') dx = -1;
        else if (walk == 's' || walk == 'S') dx = 1;
        else if (walk == 'a' || walk == 'A') dy = -1;
        else if (walk == 'd' || walk == 'D') dy = 1;
        else {
            printf("Нет такой команды.\n");
            continue;
        }

        process_step(g, p, t, dx, dy, item_names, last_event, &monster_dmg, &floor_start); //обрабатываем шаг
        if (check_end_adventure(p, t) == 1) { //проверяем, всё ли нормально с условиями похода
            running = 0; //всё плохо, приключение заканчивается
        }
    }

    save_adventure_diary(g, p, t); //функция пишет итоги в дневник
    free_entities((*g).entities); //чистим сущности
    (*g).entities = NULL;
    free_map((*g).net, (*g).x_height_map); //освобождаем карту
    (*g).net = NULL;
    printf("Память карты очищена. Возврат в меню.\n");
}
