#include <stdio.h> //printf, scanf.... для вывода и ввода
#include <string.h> //strcpy, strlen.... работа со строками
#include <stdlib.h> //malloc, free, rand, srand - блоки памяти и рандомы
#include <windows.h> //нужна для русского языка в консоли
#include <time.h> //тут живёт время
#include <locale.h> //локализация, русский язык
#include "player.h" //подключаем коробку игрока и его функции
#include "utils.h" //всякие мелкие помощники
#include "map.h" //коробка карты и приключения
#include "save.h" //сохранение и загрузка

void menu(Player *hero) {                                              //рисуем меню, чтобы было куда тыкать
    if (hero != NULL) { //если персонаж уже создан, пишем его имя
        printf("     Текстовое меню:     |Имя: %s \n", (*hero).name);
    } else { //а если нет, так и говорим
        printf("     Текстовое меню:     |Персонаж не создан \n");
    }
    printf("\n");
    printf("  [1] Посмотреть на часы                      [7]  Записать состояние в дневник\n");
    printf("  [2] Промотать время                         [8]  Отдых (Лечь спать)\n");
    printf("  [3] Посмотреть инвентарь                    [9]  Доска объявлений\n");
    printf("  [4] Выбросить предмет                       [10] Отправиться в приключение\n");
    printf("  [5] Очистка мусора                          [11] Карточка персонажа\n");
    printf("  [6] Поиск предмета по названию              [12] Статистика персонажа\n");
    printf("\n");
    printf("                                                                                    [13] Создать/пересоздать персонажа\n");
    printf("                                                                                    [14] Сохранить игру (3 слота)\n");
    printf("                                                                                    [15] Загрузить игру (3 слота)\n");
    printf("\n");
    printf("  [16] Положить предмет в слот\n");
    printf("  [0]  Выход\n");
}

int main(int argc, char *argv[]) { //кол-во аргументов, массив аргументов
    srand(time(NULL));             //рандом цепляем ко времени, иначе последовательность будет одна и та же
    SetConsoleCP(65001); //включаем русский язык на ввод
    SetConsoleOutputCP(65001); //и на вывод тоже
    skip_not_pause();
    char item_names[10][32]; //коробка с именами предметов, десять строк
    load__item_names(item_names); //тянем названия из items.txt
    Player *hero = NULL; //указатель на героя пока пустой, никто не создан
    GameTime time = {1, 8}; //коробка времени: стартуем с первого дня и восьми утра
    GameMap world = {0}; //коробка мира, всё внутри пока нули
    if (argc > 1) { //если при запуске сунули имя файла сохранения
        printf("Загружаем профиль из файла: %s\n", argv[1]);
        hero = load_from_file(argv[1], hero, &time); //сразу поднимаем героя и время из файла
        getchar();
    }
    int pick = -1; //выбор пока -1
    while (pick != 0) {
        menu(hero); //показали меню
        printf("Введите пункт: \n");

        if (scanf("%d", &pick) != 1) { //если ввели не число, ругаемся
            scanf("%*s");
            printf("Неверное значение\n");
            my_pause();
            continue;
        } //защита

        if (pick > 16 || pick < 0) { //выбор не влез в рамки меню
            printf("Неверный пункт, введите заново\n");
            my_pause();
            continue;
        } //вторая защита

        switch (pick) { //разбираем, что выбрал человек
            case 0: //выход
                printf("Выход\n");
                break;

            case 1: //посмотреть время
                show_time(&time);
                my_pause();
                break;

            case 2: //промотать время
                wait_time(&time);
                my_pause();
                break;

            case 3: //заглянуть в инвентарь
                show_inventory(hero, item_names); //отдаём указатель на игрока и коробку с предметами
                my_pause();
                break;

            case 4: //выбросить предмет
                drop_item(hero); //принимает указатель на игрока
                my_pause();
                break;

            case 5: //очистка мусора
                clear_trash(hero); //принимает указатель на игрока
                my_pause();
                break;

            case 6: //поиск предмета по имени
                getchar();
                search_n_name(hero, item_names); //принимает игрока и коробку с предметами
                getchar();
                break;

            case 7: //запись в дневник
                write_diary(&time, hero, item_names); //принимает время, героя и коробку с предметами
                my_pause();
                break;
                
            case 8: //отдых
                sleep_time(&time, hero); //принимает время и героя
                my_pause();
                break;

            case 9: //доска объявлений
                bulletin_board(&time, hero, item_names); //принимает время, героя и коробку с предметами
                my_pause();
                break;

            case 10: //отправиться в приключение
                adventure(&world, hero, &time, item_names); //принимает мир, героя, время и предметы
                my_pause();
                break;

            case 11: //карточка персонажа
                show_card(hero, item_names); //принимает героя и коробку с предметами
                my_pause();
                break;

            case 12: //статистика персонажа
                show_stats(hero); //выводим статистику героя
                my_pause();
                break;

            case 13: //создать или пересоздать персонажа
                hero = recreate_player(hero);
                skip_not_pause();
                break;

            case 14: //сохранить игру
                save_game_menu(hero, &time); //выбираем слот 1-3 и пишем туда
                my_pause();
                break;

            case 15: //загрузить игру
                hero = load_game_menu(hero, &time); //выбираем слот 1-3 и читаем оттуда
                my_pause();
                break;

            case 16: //кладём предмет в слот
                put_item(hero); //принимает указатель на игрока
                my_pause();
                break;
        }

    }

    if (world.net != NULL) {
        free_map(world.net, world.x_height_map); //чистим сетку карты, передаём адрес и высоту
    }

    if (world.entities != NULL) {
        free_entities(world.entities);
    }
    delete_player(hero); //удаляем игрока, принимаем указатель на героя
    return 0;
}
