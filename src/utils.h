#ifndef UTILS_H //защита от двойного объявления
#define UTILS_H //защита от двойного объявления
#include <windows.h>
#include "player.h"

void sleep(void); //сон на 2,5 секунды
void my_pause(void); //пауза
void skip_not_pause(void); //не пауза, просто чистим экран
void load__item_names(char item_names[][32]); //загружаем названия предметов

typedef struct { //коробка игрового времени
    int day;   //текущий день
    int hour;  //текущий час
} GameTime;

void show_time(GameTime *t); //1 пункт меню
int wait_time(GameTime *t); //2 пункт меню
void write_diary(GameTime *t, Player *p, char item_names[][32]); //7 пункт меню
void sleep_time(GameTime *t, Player *p); //8 пункт меню, сон
void bulletin_board(GameTime *t, Player *p, char item_names[][32]); //9 пункт меню

#endif
