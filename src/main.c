#include <stdio.h>
#include "player.h" //структура player.h
#include "utils.h" //структура utils.h
#include <windows.h> //ру язык
#include <locale.h> //ру язык

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    
    char item_names[10][32]; //массив создали
    load__item_names(item_names); //заполнили

    Player *hero = create_player(); //создали переменную = адрес с коробкой
    show_card(hero, item_names); //функция карта игрока
    delete_player(hero); //удалить игрока
    my_pause();
    return 0;
}