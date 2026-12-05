#ifndef PLAYER_H //защита от двойного объявления
#define PLAYER_H //защита от двойного объявления
#define MAX_ITEMS 10 //максимальное кол-во число, константа
#include <time.h> // для отслеживания времени реального


typedef enum { //коробка с перечислением реликвий
    relic_flag = 0,
    relic_ring,
    relic_boots,
    relic_rock
} RelicEffect;

typedef struct { //коробка для реликвии, а именно его тип и имя
    RelicEffect type;
    char name[32];
} Relic;

typedef struct { //коробка игрока
    char name[32]; //имя
    int hp; //здоровье
    int max_hp; //максимум здоровья
    int stamina; //стамина
    int max_stamina; //максимум стамины
    int gold; //золото
    int attack; //атака
    int defense; //защита
    int x, y; //координаты игрока
    int inventory[MAX_ITEMS]; //скок предметов в штук
    int inventory_id[MAX_ITEMS]; //какой айди предметов
    Relic activate_relic; //реликвия
    Stats stats; // стата

} Player;


typedef struct { // коробка статистики персонажа
    int steps; // кол-во всех шагов
    int resources_mined; // дОбыто ресурсов
    int monsters_killed; // убито монстров
    int max_depth; // макс глубина
    int max_dmg_dealt; // макс урон за один удар
    int max_dmg_taken; // макс впитанный урон за один удар
    int min_floor_time; // мин время этажа в сек. (-1 если не прошёл)
    int total_play_time; // суммарное рил время в игре в сек.
    time_t session_start; // время старта текущей игры
} Stats;




Player* create_player(void); //объявили функцию создания
void delete_player(Player *p); //объявили функцию удаления
void show_card(Player *p, char item_names[][32]); //объявили функцию показа карточки
void show_inventory(Player *p, char item_names[][32]); //3 пункт меню
void put_item(Player *p); //4 пункт меню
void drop_item(Player *p); //5 пункт меню
void clear_trash(Player *p); //6 пункт меню
void search_n_name(Player *p, char item_names[][32]); //7 пункт меню
Player* recreate_player(Player *p); // создание или пересоздание персонажа с подтверждением
Relic get_random_relic(void); //дать рандом реликвию
void show_relic(Player *p); //показать реликвию
void chance_relic(Player *p); //шанс на реликвию
void show_stats(Player *p); // вывод статы персонажа


#endif