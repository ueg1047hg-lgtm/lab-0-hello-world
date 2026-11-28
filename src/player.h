#ifndef PLAYER_H //защита от двойного объявления
#define PLAYER_H //защита от двойного объявления
#define MAX_ITEMS 10 //максимальное кол-во число, константа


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
} Player;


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

#endif