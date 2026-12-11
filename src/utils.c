#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utils.h" //коробка GameTime и объявления помощников

void my_pause(void) {                  //пауза между выбором и меню
    getchar();
    getchar();
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}


void skip_not_pause(void) { //не пауза, просто чистим экран
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}


void sleep(void) { //сон
    Sleep(2500);
}


void load__item_names(char item_names[][32]) {           //загружаем названия предметов
    //принимает коробку с именами предметов
    FILE *file = fopen("items.txt", "r"); //открываем файл в формате r - read
    if (file == NULL) {
        printf("Пустой/не найден items.txt, Стандартные значение приняты");
        strcpy(item_names[0], "Пусто"); //если файла нет, берём стандартные значения
        strcpy(item_names[1], "Дерево");
        strcpy(item_names[2], "Камень");
        strcpy(item_names[3], "Семена");
        strcpy(item_names[4], "Мотыга");
        strcpy(item_names[5], "Огниво");
        strcpy(item_names[6], "Часы");
        strcpy(item_names[7], "Компас");
        strcpy(item_names[8], "Карта");
        strcpy(item_names[9], "Рюкзак");
        return;
    }
    char line[256]; //одна строка, максимум 256 символов
    int id = 0; //счётчик
    while (fgets(line, sizeof(line), file) != NULL && id < 10) { //читаем, пока есть строки и айди меньше 10
        line[strcspn(line, "\n")] = '\0'; //убираем enter
        int file_id; //айди из файла
        char name[32]; //сюда кладём имя, до 31 символа
        if (sscanf(line, "%d %31[^\n]", &file_id, name) == 2) { //читаем число, пробел и название
            if (file_id >= 0 && file_id < 10) { //айди влез в диапазон
                strcpy(item_names[file_id], name); //копируем имя в нужный слот
            }
        } else {
            strcpy(item_names[id], line); //не распарсилось, кладём строку как есть
        }
        id++; //счётчик вперёд
    }
    fclose(file); //закрываем файл
}


void show_time(GameTime *t) {                      //1 пункт меню - время
    //принимает коробку игрового времени
    printf("Текущее время: День %d, %d:00\n", (*t).day, (*t).hour); //выводим время
}


int wait_time(GameTime *t) {             //2 пункт меню, возвращает 1 при успехе и 0 если нет
    //принимает коробку игрового времени
    printf("Сколько часов ждать?\n");
    int hours;
    if (scanf("%d", &hours) != 1) { //ввели не число
        scanf("%*s");
        printf("Неверное значение\n");
        return 0;
    }
    
    if (hours <= 0) { //часы меньше или равны нулю
        printf("Неверный ввод часов\n");
        return 0; //защита от минусов
    }

    int new_hour = (*t).hour + hours; //новый час = старый час плюс сколько ждём
    int new_day = (*t).day; //новый день пока равен старому

    while (new_hour >= 24) {
        new_hour -= 24;
        new_day++; //перевалили за сутки, значит новый день
    }

    if (new_day > (*t).day && new_hour >= 2) { //уже следующие сутки и два часа ночи или больше
        printf("Время %d:00. Ночью фермер хочет спать...\n", new_hour);
        return 0;
    }

    (*t).hour = new_hour; //пишем час в коробку
    (*t).day = new_day; //пишем день в коробку
    printf("Вы прождали %d часов. Стало: День %d, %d:00\n", hours, (*t).day, (*t).hour);
    return 1; //успех
}


void write_diary(GameTime *t, Player *p, char item_names[][32]) {       //7 пункт меню
    //принимает игровое время, игрока и предметы
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    FILE *file = fopen("diary.txt", "a"); //открываем diary.txt в режиме дозаписи
    if (file == NULL) { //защита
        printf("Не смог открыть дневник\n");
        return;
    }

    fprintf(file, "%s\n", (*p).name); //пишем имя фермера
    fprintf(file, "День %d, %d:00\n", (*t).day, (*t).hour); //день и время
    fprintf(file, "Здоровье: %d/%d | Выносливость: %d/%d | Золото: %d\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold);
    fprintf(file, "Атака: %d | Защита: %d | Амулет: %s\n", (*p).attack, (*p).defense, (*p).activate_relic.name);
    fprintf(file, "Инвентарь:\n"); //заголовок инвентаря

    for (int i = 0; i < MAX_ITEMS; i++) { //от 0 до 9
        int id = (*p).inventory_id[i]; //айди предмета
        int count = (*p).inventory[i]; //количество
        const char *name = item_names[id]; //имя предмета
        fprintf(file, " Слот %d: %s (id=%d), x%d\n", i, name, id, count); //слот, имя, айди и количество
    }
    fprintf(file, "\n"); //отступ
    fclose(file); //закрываем файл

    printf("Запись сделана в дневник\n");

    printf("%s\n", (*p).name); //имя
    printf("День %d, %d:00\n", (*t).day, (*t).hour); //день и час
    printf("Здоровье: %d/%d | Выносливость: %d/%d | Золото: %d\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold);
    printf("Атака: %d | Защита: %d | Амулет: %s\n", (*p).attack, (*p).defense, (*p).activate_relic.name);
    printf("Инвентарь:\n");
    for (int i = 0; i < MAX_ITEMS; i++) { //снова по константе
        int id = (*p).inventory_id[i]; //айди из коробки игрока
        int count = (*p).inventory[i]; //количество из коробки игрока
        const char *name = item_names[id]; //указатель, который менять нельзя
        printf(" Слот %d: %s (id=%d), x%d\n", i, name, id, count);
    }
}


void sleep_time(GameTime *t, Player *p) {
    //принимает игровое время и игрока
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    (*t).day += 1; //в коробку времени плюс день
    (*t).hour = 8; //и ставим восемь утра
    (*p).hp = (*p).max_hp; //здоровье восстанавливаем до максимума из той же коробки
    (*p).stamina = (*p).max_stamina; //выносливость тоже
    
    printf("Вы выспались. День %d, 8:00.\n", (*t).day);
    printf("Здоровье и выносливость восстановлены!\n");
}


void bulletin_board(GameTime *t, Player *p, char item_names[][32]) {                //9 пункт меню
    //принимает игровое время, игрока и предметы
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    FILE *in = fopen("input.txt", "r"); //открываем input.txt на чтение
    if (in == NULL) { //файла нет или он пустой
        printf("Ошибка: не удалось открыть input.txt\n");
        return;
    }
    FILE *out = fopen("output.txt", "w"); //создаём output.txt на запись
    if (out == NULL) { //не получилось
        printf("Ошибка: не удалось открыть output.txt\n");
        fclose(in); //закрываем входной файл
        return;
    }
    char line[256]; //строка до 256 символов
    printf("Активные квесты (день %d): \n", (*t).day); //печатаем сегодняшний день
    fprintf(out, "Активные квесты (день %d): \n", (*t).day); //и пишем его в output.txt
    while (fgets(line, sizeof(line), in)) { //читаем построчно из input.txt
        line[strcspn(line, "\n")] = '\0'; //убираем \n
        if (line[0] == '\0') {
            continue; //пустая строка, пропускаем
        }
        char *day_str = strtok(line, "|");
        char *author  = strtok(NULL, "|");
        char *item    = strtok(NULL, "|");
        char *reward  = strtok(NULL, "|");

        if (day_str == NULL || author == NULL || item == NULL || reward == NULL) { //чего-то не хватает
            continue;
        }
        int day = atoi(day_str); //переводим строку в число
        if (day > (*t).day) continue; //день ещё не настал, пропускаем
        int item_id = 99999999;
        for (int i = 0; i < MAX_ITEMS; i++) { //от 0 до 9
            if (strcmp(item_names[i], item) == 0) { //нашли совпадение по имени
                item_id = i;
                break;
            }
        }
        int have = 0;
        if (item_id != 99999999) { //предмет вообще есть в каталоге
            for (int i = 0; i < MAX_ITEMS; i++) { //от 0 до 9
                if ((*p).inventory_id[i] == item_id && (*p).inventory[i] > 0) { //айди совпал и количество больше нуля
                    have = 1; //нашли в рюкзаке
                    break;
                }
            }
        }
        const char *status;
        if (have == 1) {
            status = "ГОТОВО К СДАЧЕ";
        }
        else {
            status = "В ПРОЦЕССЕ";
        }
        printf("День %d | %s | %s | Награда: %s | %s\n", day, author, item, reward, status); //день, автор, предмет, награда, статус
        fprintf(out, "День %d | %s | %s | Награда: %s | %s\n", day, author, item, reward, status); //то же самое в output.txt
    }
    fclose(in); //закрыли входной файл
    fclose(out); //закрыли выходной файл
    printf("\n");
    printf("Результат записан в output.txt\n");
}
