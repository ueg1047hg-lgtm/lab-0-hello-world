#ifndef UTILS_H //защита от двойного объявления
#define UTILS_H //защита от двойного объявления
#include <windows.h>
#include "player.h"

void sleep(void); //сон 2,5сек
void my_pause(void); //пауза
void skip_not_pause(void); //не пауза
void load__item_names(char item_names[][32]); //функция выгрузки предметов

typedef struct {
    int day;   // текущий день
    int hour;  // текущее время
} GameTime;

void show_time(GameTime *t); //1 пункт меню
int wait_time(GameTime *t); //2 пункт меню
void write_diary(GameTime *t, Player *p, char item_names[][32]); //8 пункт меню
void sleep_time(GameTime *t, Player *p); //9 пункт меню (сон)
void bulletin_board(GameTime *t, Player *p, char item_names[][32]); //10 пункт меню

#endif