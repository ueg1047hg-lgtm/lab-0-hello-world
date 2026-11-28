#ifndef ENTITY_H //защита от двойного объявления
#define ENTITY_H //защита от двойного объявления
#include "player.h"

enum EntityType { //типы сущностей на карте
    ENT_TREE, //дерево
    ENT_ROCK, //камень
    ENT_HEAL, //целебный куст
    ENT_MONSTER //монстр
};

typedef struct { //коробка сущности на этаже
    enum EntityType type; //тип объекта
    char symbol; //символ на карте ('T', 'R', '+', 'M')
    int x; //координата x (высота)
    int y; //координата y (ширина)
    int hp; //здоровье(прочность)
    int max_hp; //макс здоровье(прочность)
    int attack; //урон
    int defense; //защита
    int drop_item_id; //айди предмета, который выпадет
    int is_alive; //1 -  живое и на карте, 0 - умерло или собрано
} Entity;

Entity* create_entities(int count); //выделение памяти под массив сущностей
void free_entities(Entity *entities); //очистка памяти массива сущностей
int find_entity(Entity *entities, int count, int x, int y); //поиск entity по координатам
typedef struct GameMap GameMap;

#endif
