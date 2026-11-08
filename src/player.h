#ifndef PLAYER_H //защита от двойного объявления
#define PLAYER_H //защита от двойного объявления

#define MAX_ITEMS 10 //максимальное кол-во число, константа

typedef struct { //коробка игрока
    char name[32];
    int hp; //здоровье
    int max_hp; //максимум здоровья
    int stamina; //стамина
    int max_stamina; //максимум стамины
    int gold; //золото
    int x, y; //координаты игрока
    int inventory[MAX_ITEMS]; //скок предметов в штук
    int inventory_id[MAX_ITEMS]; //какой айди предметов
} Player;

Player* create_player(void); //объявили функцию создания
void delete_player(Player *p); //объявили функцию удаления
void show_card(Player *p, char item_names[][32]); //объявили функцию показа карточки
void show_inventory(Player *p, char item_names[][32]); //3 пункт меню
void put_item(Player *p); //4 пункт меню
void drop_item(Player *p); //5 пункт меню
void clear_trash(Player *p); //6 пункт меню
void search_n_name(Player *p, char item_names[][32]); //7 пункт меню

#endif