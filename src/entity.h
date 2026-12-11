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
    char symbol; //символ на карте: 'T', 'R', '+', 'M'
    int x; //координата x, высота
    int y; //координата y, ширина
    int hp; //здоровье, оно же прочность
    int max_hp; //максимум здоровья
    int attack; //урон
    int defense; //защита
    int drop_item_id; //айди предмета, который выпадет
    int is_alive; //1 - живое и стоит на карте, 0 - умерло или собрано
} Entity;

Entity* create_entities(int count); //выделяем память под массив сущностей
void free_entities(Entity *entities); //чистим память массива сущностей
int find_entity(Entity *entities, int count, int x, int y); //ищем entity по координатам
typedef struct GameMap GameMap; //предупреждаем, что GameMap объявится позже

#endif
