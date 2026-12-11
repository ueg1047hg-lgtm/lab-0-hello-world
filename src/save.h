#ifndef SAVE_H //защита от двойного объявления
#define SAVE_H //защита от двойного объявления
#include "player.h" //коробка игрока
#include "utils.h" //коробка времени

void show_slots_preview(void); //показать превью всех трёх слотов
int save_to_file(const char *filename, Player *p, GameTime *t); //записать игрока и время в файл
Player* load_from_file(const char *filename, Player *old_p, GameTime *t); //загрузить игрока и убрать старого

void save_game_menu(Player *p, GameTime *t); //выбор слота 1-3 для сохранения
Player* load_game_menu(Player *old_p, GameTime *t); //выбор слота 1-3 для загрузки

#endif
