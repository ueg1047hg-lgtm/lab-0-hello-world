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
    if (hero != NULL) { //если перс не создан
        printf("     Текстовое меню:     |Имя: %s \n", (*hero).name);
    } else {
        printf("     Текстовое меню:     |Персонаж не создан \n");
    }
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
    printf("  [12] Карточка персонажа\n");
    printf("  [13] Создать/пересоздать персонажа\n");
}

int main() {
    srand(time(NULL));             //рандом зависит от времени, чтобы не было повторений последовательности
    SetConsoleCP(65001); //для русский язык
    SetConsoleOutputCP(65001); //для русский язык
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    char item_names[10][32]; //массив с именами предметов
    load__item_names(item_names); //загрузили название предметов из items.txt
    Player *hero = NULL; //создали указатель hero, там пусто
    GameTime time = {1, 8}; //создали коробку со временем и загрузили в него время(1 день, 8 часов)
    GameMap world = {0}; //создали коробку карты, заполнили всё внутри нулями
    int pick = -1; //выбор равен -1
    while (pick != 0) {
        menu(hero); //вызвали меню
        printf("Введите пункт: \n");

        if (scanf("%d", &pick) != 1) { //если ввод не является числом
            scanf("%*s");
            printf("Неверное значение\n");
            my_pause();
            continue;
        } //защита
        if (pick >13 || pick <0) { //если выбор не входит в рамки меню
            printf("Неверный пункт, введите заново\n");
            my_pause();
            continue;
        } //2 защита


        switch (pick) { // кейсы для меню
            case 0: //выход
                printf("Выход\n");
                break;

            case 1: //время
                show_time(&time);
                my_pause();
                break;

            case 2: //работа по часам
                printf("Сколько часов ждать?\n");
                int work;
                if (scanf("%d", &work) != 1) { //если ввод не является числом
                    scanf("%*s");
                    printf("Неверное значение\n");
                } else {
                    wait_time(&time, work); //принимает указатель на час/день и время работы в часах
                }
                my_pause();
                break;

            case 3: //просмотр инвентаря
                show_inventory(hero, item_names); //принимает на вход указатель на игрока и массив с предметами
                my_pause();
                break;

            case 4: //кладём предмет в слот
                put_item(hero); //принимает на вход указатель на игрока
                my_pause();
                break;

            case 5: //выбросить предмет
                drop_item(hero); //принимает на вход указатель на игрока
                my_pause();
                break;

            case 6: //очистка мусора
                clear_trash(hero); //принимает на вход указатель на игрока
                my_pause();
                break;

            case 7: //поиск предмета по имени
                getchar();
                search_n_name(hero, item_names); //принимает на вход указатель на игрока и массив с предметами
                getchar();
                break;

            case 8: //запись в дневник
                write_diary(&time, hero, item_names); //принимает на вход указатель на час/день, указатель на героя и массив с предметами
                my_pause();
                break;
                
            case 9: //отдых
                sleep_time(&time, hero); //принимает на вход указатель на час/день и указатель на героя
                my_pause();
                break;

            case 10: //доска объявлений
                bulletin_board(&time, hero, item_names); //принимает на вход указатель на время, указатель на героя, массив с предметами
                my_pause();
                break;

            case 11: //отправиться в приключение
                adventure(&world, hero, &time, item_names); //принимает на вход указатель на мир, указатель на героя, указатель на час/день
                my_pause();
                break;

            case 12: // посмотреть карточку
                show_card(hero, item_names); //принимает на вход указатель на героя и массив с предметами
                my_pause();
                break;

            case 13: //добавить/перезаписать персонажа
                if (hero != NULL) {
                    printf("Персонаж уже создан. Пересоздать?(1-да; 0-нет)");
                    int confirm;

                    if (scanf("%d", &confirm) != 1) {
                        scanf("%*s");
                        printf("Неверное значение\n");
                        my_pause();
                        break; //защита
                    }

                    if (confirm != 1) {
                        printf("Отмена.\n");
                        my_pause();
                        break;
                    }
                    delete_player(hero);
                }
                getchar();
                hero = create_player();
                my_pause();
                break;
        }
    }

    if (world.net != NULL) {
        free_map(world.net, world.x_height_map); //освобождаем память, принимает на вход адрес сетки карты и высоту сетки
    }
    delete_player(hero); //удалить игрока, принимаем на вход указатель на героя
    return 0;
}