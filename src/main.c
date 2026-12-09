#include <stdio.h> //printf, scanf....
#include <string.h> //strcpy, strlen....
#include <stdlib.h> // malloc, free, rand, srand - блоки памяти, рандомы
#include <windows.h> //на всяк для ру языка
#include <time.h> //время
#include <locale.h> //ру язык
#include "player.h" //player.h
#include "utils.h" //utils.h
#include "map.h" //map.h
#include "save.h" //save.h 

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
    printf("  [14] Сохранить игру (3 слота)\n");
    printf("  [15] Загрузить игру (3 слота)\n");
    printf("  [16] Статистика персонажа\n");
}

int main(int argc, char *argv[]) {
    srand(time(NULL));             //рандом зависит от времени, чтобы не было повторений последовательности
    SetConsoleCP(65001); //для русский язык
    SetConsoleOutputCP(65001); //для русский язык
    skip_not_pause();
    char item_names[10][32]; //массив с именами предметов
    load__item_names(item_names); //загрузили название предметов из items.txt
    Player *hero = NULL; //создали указатель hero, там пусто
    GameTime time = {1, 8}; //создали коробку со временем и загрузили в него время(1 день, 8 часов)
    GameMap world = {0}; //создали коробку карты, заполнили всё внутри нулями
    if (argc > 1) { //если при запуске передали имя файла сохранения в командной строке
        printf("Загружаем профиль из файла: %s\n", argv[1]);
        hero = load_from_file(argv[1], hero, &time); //сразу загружаем персонажа и статистику
        my_pause();
    }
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
        if (pick >16 || pick <0) { //если выбор не входит в рамки меню
            printf("Неверный пункт, введите заново\n");
            my_pause();
            continue;
        } //2 защита


        switch (pick) { // кейсы для меню
            case 0: // выход
                printf("Выход\n");
                break;

            case 1: // время
                show_time(&time);
                my_pause();
                break;

            case 2: // ждать время
                wait_time(&time);
                my_pause();
                break;

            case 3: // просмотр инвентаря
                show_inventory(hero, item_names); //принимает на вход указатель на игрока и массив с предметами
                my_pause();
                break;

            case 4: // кладём предмет в слот
                put_item(hero); //принимает на вход указатель на игрока
                my_pause();
                break;

            case 5: // выбросить предмет
                drop_item(hero); //принимает на вход указатель на игрока
                my_pause();
                break;

            case 6: // очистка мусора
                clear_trash(hero); //принимает на вход указатель на игрока
                my_pause();
                break;

            case 7: // поиск предмета по имени
                getchar();
                search_n_name(hero, item_names); //принимает на вход указатель на игрока и массив с предметами
                getchar();
                break;

            case 8: // запись в дневник
                write_diary(&time, hero, item_names); //принимает на вход указатель на час/день, указатель на героя и массив с предметами
                my_pause();
                break;
                
            case 9: // отдых
                sleep_time(&time, hero); //принимает на вход указатель на час/день и указатель на героя
                my_pause();
                break;

            case 10: // доска объявлений
                bulletin_board(&time, hero, item_names); //принимает на вход указатель на время, указатель на героя, массив с предметами
                my_pause();
                break;

            case 11: // отправиться в приключение
                adventure(&world, hero, &time, item_names); //принимает на вход указатель на мир, указатель на героя, указатель на час/день
                my_pause();
                break;

            case 12: // посмотреть карточку
                show_card(hero, item_names); //принимает на вход указатель на героя и массив с предметами
                my_pause();
                break;

            case 13: // создать/пересоздать персонажа
                hero = recreate_player(hero);
                skip_not_pause();
                break;

            case 14: // сохранить игру
                save_game_menu(hero, &time); //выбираем слот 1-3 и сохраняем
                my_pause();
                break;

            case 15: // загрузить игру
                hero = load_game_menu(hero, &time); //выбираем слот 1-3 и загружаем
                my_pause();
                break;

            case 16: // статистика персонажа
                show_stats(hero); //выводим статистику героя
                my_pause();
                break;
        }
    }

    if (world.net != NULL) {
        free_map(world.net, world.x_height_map); //освобождаем память, принимает на вход адрес сетки карты и высоту сетки
    }
    if (world.entities != NULL) {
        free_entities(world.entities);
    }
    delete_player(hero); //удалить игрока, принимаем на вход указатель на героя
    return 0;
}