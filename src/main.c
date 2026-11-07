#include <stdio.h> //printf, scanf....
#include <string.h> //strcpy, strlen....
#include <stdlib.h> // malloc, free, rand, srand - блоки памяти, рандомы
#include <windows.h> //на всяк для ру языка
#include <time.h> //время
#include <locale.h> //ру язык
#include "player.h" //player.h
#include "utils.h" //utils.h

void menu(Player *hero) {                                              //функция меню
    printf("     Текстовое меню:     |Имя: %s \n", (*hero).name);
    printf("  [0] Выход\n");
    printf("  [1] Посмотреть на часы\n");
    printf("  [2] Промотать время\n");
}

int main() {                 
    srand(time(NULL));             //рандом зависит от времени, чтобы не было повторений последовательности
    SetConsoleCP(65001); //русский язык
    SetConsoleOutputCP(65001); //русский язык
    char item_names[10][32]; //массив создали
    load__item_names(item_names); //загрузка название предметов
    Player *hero = create_player(); //создали игрока (имя спрашивается внутри)
    GameTime time = {1, 8}; //создали коробку со временем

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
        if (pick >2 || pick <0) {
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
        }
    }

    delete_player(hero); //удалить игрока
    return 0;
}