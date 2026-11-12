#include <stdio.h> //printf, scanf....
#include <string.h> //strcpy, strlen....
#include <stdlib.h> // malloc, free, rand, srand - блоки памяти, рандомы
#include <windows.h> //на всяк для ру языка
#include <time.h> //время
#include <locale.h> //ру язык
#include "player.h" //player.h
#include "utils.h" //utils.h
#include "map.h" //map.h

void menu(Player *hero) {                                              //функция меню
    printf("     Текстовое меню:     |Имя: %s \n", (*hero).name);
    printf("  [0] Выход\n");
    printf("  [1] Посмотреть на часы\n");
    printf("  [2] Промотать время\n");
    printf("  [3] Посмотреть инвентарь\n");
    printf("  [4] Положить предмет в слот\n");
    printf("  [5] Выбросить предмет\n");
    printf("  [6] Очистка мусора\n");
    printf("  [7] Поиск предмета по названию\n");
    printf("  [8] Записать состояние в дневник\n");
    printf("  [9] Отдых (Лечь спать)\n");
    printf("  [10] Доска объявлений\n");
    printf("  [11] Отправиться в приключение\n");
}

int main() {                 
    srand(time(NULL));             //рандом зависит от времени, чтобы не было повторений последовательности
    SetConsoleCP(65001); //русский язык
    SetConsoleOutputCP(65001); //русский язык
    char item_names[10][32]; //массив создали
    load__item_names(item_names); //загрузка название предметов
    Player *hero = create_player(); //создали игрока
    GameTime time = {1, 8}; //создали коробку со временем
    GameMap world = {0}; //создали коробку карты
    int pick = -1; //ввели выбор
    while (pick != 0) {
        menu(hero); //вызывается меню
        printf("Введите пункт: \n");
        if (scanf("%d", &pick) != 1) {
            scanf("%*s");
            printf("Неверное значение\n");
            my_pause();
            continue;
        } //защита от дурака
        if (pick >11 || pick <0) {
            printf("Неверный пункт, введите заново\n");
            my_pause();
            continue;
        } //2 защита от дурака


        switch (pick) { // кейсы для меню
            case 0: //выход
                printf("   Выход   \n");
                break;

            case 1: //время
                show_time(&time);
                my_pause();
                break;

            case 2: //работа по часам
                printf("Сколько часов ждать?\n");
                int work;
                if (scanf("%d", &work) != 1) {
                    scanf("%*s");
                    printf("Неверное значение\n");
                } else {
                    wait_time(&time, work);
                }
                my_pause();
                break;

            case 3: //просмотр инвентаря
                show_inventory(hero, item_names);
                my_pause();
                break;

            case 4: //кладём предмет в слот
                put_item(hero);
                my_pause();
                break;

            case 5: //выбросить предмет
                drop_item(hero);
                my_pause();
                break;

            case 6: //очистка мусора
                clear_trash(hero);
                my_pause();
                break;

            case 7: //поиск предмета по имени
                getchar();
                search_n_name(hero, item_names);
                getchar();
                break;

            case 8: //запись в дневник
                write_diary(&time, hero, item_names);
                my_pause();
                break;
                
            case 9: //отдых
                sleep_time(&time, hero);
                my_pause();
                break;

            case 10: //доска объявлений
                bulletin_board(&time, hero, item_names);
                my_pause();
                break;
            case 11: //отправиться в приключение
                adventure(&world, hero, &time);
                my_pause();
                break;
        }
    }

    if (world.net != NULL) {
        free_map(world.net, world.x_height_map);
    }
    delete_player(hero); //удалить игрока
    return 0;
}