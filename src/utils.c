#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utils.h" //структура utils.h

void my_pause(void) {                  // пауза между выбором и меню
    getchar();
    getchar();
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}


void skip_not_pause(void) { //не пауза
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}


void sleep(void) { //сон
    Sleep(2500);
}


void load__item_names(char item_names[][32]) {           //функция для предметов
    //принимает предметы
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
    while (fgets(line, sizeof(line), file) != NULL && id < 10) { //пока строка не равна NULL И айди<10
        line[strcspn(line, "\n")] = '\0'; //убираем лишний символ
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
    fclose(file); //закрыл файл
}


void show_time(GameTime *t) {                      //1 пункт меню - ВРЕМЯ
    //принимает игровое время
    printf("Текущее время: День %d, %d:00\n", (*t).day, (*t).hour); //вывод времени
}


int wait_time(GameTime *t) {             //2 пункт меню(возвращает 1 - успешно, 0 - если нет)
    //принимает игровое время
    printf("Сколько часов ждать?\n");
    int hours;
    if (scanf("%d", &hours) != 1) { // если ввели не число
        scanf("%*s");
        printf("Неверное значение\n");
        return 0;
    }
    
    if (hours <= 0) { //если часы меньше 0
        printf("Неверный ввод часов\n");
        return 0; // защита при минус значениях
    }

    int new_hour = (*t).hour + hours; // новый час = часу из коробки + n часов
    int new_day = (*t).day; //новый день = день из коробки

    while (new_hour >= 24) {
        new_hour -= 24;
        new_day++; // смена дня при часов>24
    }

    if (new_day > (*t).day && new_hour >= 2) { //если 2 часа ночи или больше
        printf("Время %d:00. Ночью фермер хочет спать...\n", new_hour);
        return 0;
    }

    (*t).hour = new_hour; //запись в коробку час
    (*t).day = new_day; //запись в коробку день
    printf("Вы прождали %d часов. Стало: День %d, %d:00\n", hours, (*t).day, (*t).hour);
    return 1; //возвращаем 1
}


void write_diary(GameTime *t, Player *p, char item_names[][32]) {       //8 пункт меню
    //принимает игровое время, игрока, предметы
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    FILE *file = fopen("diary.txt", "a"); //открыли diary.txt в формате дозаписи(Append)
    if (file == NULL) { //защита
        printf("Не смог открыть дневник\n");
        return;
    }

    fprintf(file, "%s\n", (*p).name); //вводим имя фермера в txt
    fprintf(file, "День %d, %d:00\n", (*t).day, (*t).hour); //день, время
    fprintf(file, "Здоровье: %d/%d | Выносливость: %d/%d | Золото: %d\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold);
    fprintf(file, "Атака: %d | Защита: %d | Амулет: %s\n", (*p).attack, (*p).defense, (*p).activate_relic.name);
    fprintf(file, "Инвентарь:\n"); //инвентарь

    for (int i = 0; i < MAX_ITEMS; i++) { //от 0 до 9 цикл
        int id = (*p).inventory_id[i]; //айди
        int count = (*p).inventory[i]; //количество
        const char *name = item_names[id]; //имя предмета
        fprintf(file, " Слот %d: %s (id=%d), x%d\n", i, name, id, count); //слот, имя, его айди и кол-во
    }
    fprintf(file, "\n"); //сделали отступ
    fclose(file); //закрыли файл

    printf("Запись сделана в дневник\n");

    printf("%s\n", (*p).name); //имя
    printf("День %d, %d:00\n", (*t).day, (*t).hour); //день, час
    printf("Здоровье: %d/%d | Выносливость: %d/%d | Золото: %d\n", (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina, (*p).gold);
    printf("Атака: %d | Защита: %d | Амулет: %s\n", (*p).attack, (*p).defense, (*p).activate_relic.name);
    printf("Инвентарь:\n");
    for (int i = 0; i < MAX_ITEMS; i++) { //цикл по константе
        int id = (*p).inventory_id[i]; //айди и коробки игрока
        int count = (*p).inventory[i]; //кол-во из коробки игрока
        const char *name = item_names[id]; //указатель который незя менять
        printf(" Слот %d: %s (id=%d), x%d\n", i, name, id, count);
    }
}


void sleep_time(GameTime *t, Player *p) {
    //принимает игровое время, игрока
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    (*t).day += 1; //в коробку +1
    (*t).hour = 8; //в коробку +8
    (*p).hp = (*p).max_hp; //в коробку макс хп из той же коробки
    (*p).stamina = (*p).max_stamina; //в коробку макс стамину из той же коробки
    
    printf("Вы выспались. День %d, 8:00.\n", (*t).day);
    printf("Здоровье и выносливость восстановлены!\n");
}


void bulletin_board(GameTime *t, Player *p, char item_names[][32]) {                //9 пункт меню
    //принимает игровое время, игрока, предметы
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    FILE *in = fopen("input.txt", "r"); //открыли input.txt в формате чтения(read) указатель
    if (in == NULL) { //если пусто/не существует
        printf("Ошибка: не удалось открыть input.txt\n");
        return;
    }
    FILE *out = fopen("output.txt", "w"); //создали в формате записи(Write) указатель
    if (out == NULL) { //если пусто/не существует
        printf("Ошибка: не удалось открыть output.txt\n");
        fclose(in); //закрыли файл
        return;
    }
    char line[256]; //читаем строку до 256символов
    printf("Активные квесты (день %d): \n", (*t).day); //сегодняшний день напечатали
    fprintf(out, "Активные квесты (день %d): \n", (*t).day); //сегодняшние квесты записали в output.txt
    while (fgets(line, sizeof(line), in)) { //если есть что-то в input.txt пишем в линию
        line[strcspn(line, "\n")] = '\0'; //убираем \n
        if (line[0] == '\0') {
            continue; //если строка пустая, то пропуск
        }
        char *day_str = strtok(line, "|");
        char *author  = strtok(NULL, "|");
        char *item    = strtok(NULL, "|");
        char *reward  = strtok(NULL, "|");

        if (day_str == NULL || author == NULL || item == NULL || reward == NULL) { //если чего то нет - пропуск
            continue;
        }
        int day = atoi(day_str); //перевод строки в число
        if (day > (*t).day) continue; //не тот день = пропуск
        int item_id = 99999999;
        for (int i = 0; i < MAX_ITEMS; i++) { //от 0 до 9
            if (strcmp(item_names[i], item) == 0) { //если нашло совпадение
                item_id = i;
                break;
            }
        }
        int have = 0;
        if (item_id != 99999999) { //если нашлось в инвентаре
            for (int i = 0; i < MAX_ITEMS; i++) { //от 0 до 9
                if ((*p).inventory_id[i] == item_id && (*p).inventory[i] > 0) { //если айди == айди И кол-во больше 0
                    have = 1; // Нашли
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
        printf("День %d | %s | %s | Награда: %s | %s\n", day, author, item, reward, status); //в консоль день|автор|предмет|награда|статус
        fprintf(out, "День %d | %s | %s | Награда: %s | %s\n", day, author, item, reward, status); //в output.txt день|автор|предмет|награда|статус
    }
    fclose(in); //закрыли файл
    fclose(out); //закрыли файл
    printf("\n");
    printf("Результат записан в output.txt\n");
}
