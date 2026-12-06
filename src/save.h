#ifndef SAVE_H //защита от двойного объявления
#define SAVE_H //защита от двойного объявления
#include "player.h" //player.h для работы функций
#include "utils.h" //utils.h для работы функций

void show_slots_preview(void); //показать превью всех 3 слотов сохранений
int save_to_file(const char *filename, Player *p, GameTime *t); //записать коробку игрока и время в файл
Player* load_from_file(const char *filename, Player *old_p, GameTime *t); //загрузить игрока из файла с очисткой старого

void save_game_menu(Player *p, GameTime *t); //выбор слота 1-3 для сохранения
Player* load_game_menu(Player *old_p, GameTime *t); //выбор слота 1-3 для загрузки

#endif
