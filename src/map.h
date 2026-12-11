#ifndef MAP_H //защита от двойного объявления
#define MAP_H //защита от двойного объявления
#include "player.h" //коробка игрока
#include "utils.h" //время и помощники
#include "entity.h" //сущности на карте
#define GOLD_CONST 10 //константа для золота

typedef struct GameMap {    //коробка данных про карту
    char **net;   //сетка карты, указатель на указатель
    int x_height_map;       //высота сетки по x
    int y_width_map;       //ширина сетки по y
    int hero_xpos;   //позиция героя по x
    int hero_ypos;   //позиция героя по y
    int in_cave;    //в пещере или нет
    int depth;      //глубина
    int journey_cards;  //сколько карт пройдено
    Entity *entities; //массив сущностей на этаже
    int entity_count; //сколько всего сущностей
    int mined_count; //сколько ресурсов добыто за поход
    int killed_count; //сколько монстров убито
} GameMap;

//объявляем функции
char **dedicated_map(int x_height_map, int y_width_map);
void free_map(char **map, int x_height_map);
void random_place(GameMap *g, char sym);
void generate_forest(GameMap *g);
void generate_cave(GameMap *g);
void draw_map(GameMap *g, Player *p, char *last_event, int monster_dmg);
int move_hero(GameMap *g, int dx, int dy);
void adventure(GameMap *g, Player *p, GameTime *t, char item_names[][32]);
void generate_entities(GameMap *g);
void interact_entity(GameMap *g, Player *p, int idx, char item_names[][32], char *last_event);
void move_monsters(GameMap *g, Player *p, int *monster_dmg);

#endif
