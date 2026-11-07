#include <stdio.h> //принты
#include <stdlib.h> //память
#include <string.h> //strcpy/strlen
#include "player.h" //структура player.h


Player* create_player(void) { //функция возвращает адрес на игрока
    Player *p = (Player*)malloc(sizeof(Player)); //выделяем память с sizeof(Player) байт с адресом на Player
                                                 //и записываем адрес в p
    if (p == NULL) {
        printf("ОШИБКА: Нехватка памяти!\n"); //проверка на память
        return NULL;
    }

    printf("Введите имя фермера: ");
    fgets((*p).name, 32, stdin); //записываем с клавы для имени до 32 символов в (*p).name
    (*p).name[strcspn((*p).name, "\n")] = '\0'; //меняем enter на \0

    if (strlen((*p).name) == 0) {
        strcpy((*p).name, "Неизвестный"); //если имя не ввели
    }

    (*p).hp = 100; //хп
    (*p).max_hp = 100; //макс хп
    (*p).stamina = 50; //стамина
    (*p).max_stamina = 50; //макс стамина
    (*p).gold = 0; //голда
    (*p).x = 0; //координана x
    (*p).y = 0; // координата y

    for (int i = 0; i < MAX_ITEMS; i++) { //перебор
        (*p).inventory[i] = 0; //очищаем кол-во предметов
        (*p).inventory_id[i] = 0; //очищаем айди предметов
    }

    return p; // Возвращаем адрес игрока после создания
}


void delete_player(Player *p) { //функция принимает указатель p
    if (p == NULL) { //если пустой то скип
        return;
    }
    printf("Память структуры по адресу %p освобождена\n", (void*)p); //отчёт
    free(p); //память свободна
}


void show_card(Player *p, char item_names[][32]) { //функция принимает игрока/название предметов
    if (p == NULL) {
        printf("ОШИБКА: Персонажа не существует!\n"); //защита
        return;
    }

    printf("\n Карточка персонажа: \n");
    printf("Имя: %s\n", (*p).name); //имя
    printf("Здоровье: %d/%d\n", (*p).hp, (*p).max_hp); //здоровье
    printf("Выносливость: %d/%d\n", (*p).stamina, (*p).max_stamina); //стамина
    printf("Золото: %d\n", (*p).gold); //золото
    printf("Координаты: [%d, %d]\n", (*p).x, (*p).y); //координаты
    printf("Инвентарь:\n");

    int flagg = 0; //флаг
    for (int i = 0; i < MAX_ITEMS; i++) { //перебор до макс кол-во предметов
        if ((*p).inventory[i] > 0) { //если слот не пустой
            int id = (*p).inventory_id[i]; //записываем айди предмета
            printf("  Слот %d: %s (x%d)\n", i, item_names[id], (*p).inventory[i]); //выводим слот, имя, 
                                                                                   //кол-во
            flagg = 1;
        }
    }
    
    if (flagg == 0) {
        printf(" (Пусто)\n"); //пусто
    }
}