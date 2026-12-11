#ifndef PLAYER_H //защита от двойного объявления
#define PLAYER_H //защита от двойного объявления
#define MAX_ITEMS 10 //максимум предметов, константа
#include <time.h> //нужна для реального времени


typedef enum { //коробка с перечислением реликвий
    relic_flag = 0, //амулета нет
    relic_ring, //кольцо
    relic_boots, //сапоги
    relic_rock //камень
} RelicEffect;

typedef struct { //коробка реликвии: тип и имя
    RelicEffect type;
    char name[32];
} Relic;


typedef struct { //коробка статистики игрока
    int steps; //сколько всего шагов сделано
    int resources_mined; //добыто ресурсов
    int monsters_killed; //убито монстров
    int max_depth; //максимальная глубина
    int max_dmg_dealt; //макс урон за один удар
    int max_dmg_taken; //макс полученный урон за один удар
    int min_floor_time; //лучшее время этажа, -1 если рекорда нет
    int total_play_time; //суммарное реальное время в игре
    time_t session_start; //когда началась текущая сессия
} Stats;


typedef struct { //коробка игрока
    char name[32]; //имя
    int hp; //здоровье
    int max_hp; //максимум здоровья
    int stamina; //выносливость
    int max_stamina; //максимум выносливости
    int gold; //золото
    int attack; //атака
    int defense; //защита
    int x, y; //координаты игрока
    int inventory[MAX_ITEMS]; //сколько предметов в каждой ячейке
    int inventory_id[MAX_ITEMS]; //айди предметов по слотам
    Relic activate_relic; //активная реликвия
    Stats stats; //статистика

} Player;


Player* create_player(void); //создаём игрока, отдаём его адрес
void delete_player(Player *p); //удаляем игрока и чистим память
void show_card(Player *p, char item_names[][32]); //показываем карточку персонажа
void show_inventory(Player *p, char item_names[][32]); //3 пункт меню
void put_item(Player *p); //16 пункт меню
void drop_item(Player *p); //4 пункт меню
void clear_trash(Player *p); //5 пункт меню
void search_n_name(Player *p, char item_names[][32]); //6 пункт меню
Player* recreate_player(Player *p); //создание или пересоздание персонажа с подтверждением
Relic get_random_relic(void); //выдать случайную реликвию
void show_relic(Player *p); //показать реликвию
void chance_relic(Player *p); //шанс на реликвию
void show_stats(Player *p); //вывести статистику персонажа


#endif
