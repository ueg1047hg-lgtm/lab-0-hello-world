#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utils.h" //структура utils.h

void my_pause(void) {                  // пауза между выбором и меню
    getchar();
    getchar();
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}


void load__item_names(char item_names[][32]) {           //функция для предметов
    FILE *file = fopen("items.txt", "r"); //Открывать файл в формате r - read
    if (file == NULL) {
        printf("Пустой/не найден items.txt, Стандартные значение приняты");
        strcpy(item_names[0], "Пусто"); //стандартные значения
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
    char line[256]; //строка одна из 256 символов
    int id = 0; //счётчик
    while (fgets(line, sizeof(line), file) != NULL && id < 10) { //пока строка есть(не ничего) И айди<10
        line[strcspn(line, "\n")] = '\0'; //убираем \n
        int file_id; //файл id
        char name[32]; //для имени предмета  до 31символа
        if (sscanf(line, "%d %31[^\n]", &file_id, name) == 2) { //читаем два значения(число - пробел - название предмета), если их 2, то
            if (file_id >= 0 && file_id < 10) { //если айди в поле, то
                strcpy(item_names[file_id], name); //копируем имя в нужный айди
            }
        } else {
            strcpy(item_names[id], line); //иначе кладём линию
        }
        id++; //прибавка к счётчику
    }
    fclose(file);
}


void show_time(GameTime *t) {                      //1 пункт меню - ВРЕМЯ(функция принимает указатель на gametime коробку)
    printf("Текущее время: День %d, %d:00\n", (*t).day, (*t).hour); //вывод времени
}


int wait_time(GameTime *t, int hours) {             //2 пункт меню
    if (hours <= 0) {
        printf("Неверный ввод часов\n");
        return 0; // защита при минус значениях
    }

    int new_hour = (*t).hour + hours;
    int new_day = (*t).day;

    while (new_hour >= 24) {
        new_hour -= 24;
        new_day++; // смена дня при часов>24
    }

    if (new_day > (*t).day && new_hour >= 2) { //если 2 часа ночи или больше
        printf("Время %d:00. Ночью фермер хочет спать...\n", new_hour);
        return 0;
    }

    (*t).hour = new_hour;
    (*t).day = new_day;
    printf("Вы прождали %d часов. Стало: День %d, %d:00\n", hours, (*t).day, (*t).hour);
    return 1;
}


void write_diary(GameTime *t, Player *p, char item_names[][32]) {
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    FILE *file = fopen("diary.txt", "a");
    if (file == NULL) {
        printf("Не смог открыть дневник\n");
        return;
    }

    fprintf(file, "%s\n", (*p).name);
    fprintf(file, "День %d, %d:00\n", (*t).day, (*t).hour);
    fprintf(file, "Инвентарь:\n");

    for (int i = 0; i < MAX_ITEMS; i++) {
        int id = (*p).inventory_id[i];
        int count = (*p).inventory[i];
        const char *name = item_names[id];
        fprintf(file, " Слот %d: %s (id=%d), x%d\n", i, name, id, count);
    }
    fprintf(file, "\n");
    fclose(file);

    printf("Запись сделана в дневник\n");

    printf("%s\n", (*p).name);
    printf("День %d, %d:00\n", (*t).day, (*t).hour);
    printf("Инвентарь:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        int id = (*p).inventory_id[i];
        int count = (*p).inventory[i];
        const char *name = item_names[id];
        printf(" Слот %d: %s (id=%d), x%d\n", i, name, id, count);
    }
}


void sleep_time(GameTime *t, Player *p) {
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    (*t).day += 1;
    (*t).hour = 8;
    (*p).hp = (*p).max_hp;
    (*p).stamina = (*p).max_stamina;
    
    printf("Вы выспались. День %d, 8:00.\n", (*t).day);
    printf("Здоровье и выносливость восстановлены!\n");
}


void bulletin_board(GameTime *t, Player *p, char item_names[][32]) {
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    FILE *in = fopen("input.txt", "r");
    if (in == NULL) {
        printf("Ошибка: не удалось открыть input.txt\n");
        return;
    }
    FILE *out = fopen("output.txt", "w");
    if (out == NULL) {
        printf("Ошибка: не удалось открыть output.txt\n");
        fclose(in);
        return;
    }
    char line[256];
    printf("Активные квесты (день %d): \n", (*t).day);
    fprintf(out, "Активные квесты (день %d): \n", (*t).day);
    
    while (fgets(line, sizeof(line), in)) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        char *day_str = strtok(line, "|");
        char *author  = strtok(NULL, "|");
        char *item    = strtok(NULL, "|");
        char *reward  = strtok(NULL, "|");

        if (day_str == NULL || author == NULL || item == NULL || reward == NULL) {
            continue;
        }
        int day = atoi(day_str);
        if (day > (*t).day) continue;
        
        int item_id = 99999999;
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (strcmp(item_names[i], item) == 0) {
                item_id = i;
                break;
            }
        }
        int have = 0;
        if (item_id != 99999999) {
            for (int i = 0; i < MAX_ITEMS; i++) {
                if ((*p).inventory_id[i] == item_id && (*p).inventory[i] > 0) {
                    have = 1;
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
        printf("День %d | %s | %s | Награда: %s | %s\n", day, author, item, reward, status);
        fprintf(out, "День %d | %s | %s | Награда: %s | %s\n", day, author, item, reward, status);
    }
    fclose(in);
    fclose(out);
    printf("\n");
    printf("Результат записан в output.txt\n");
}