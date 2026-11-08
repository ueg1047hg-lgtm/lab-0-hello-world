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
        printf("ОШИБКА: Персонажа нет...\n"); //защита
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


void show_inventory(Player *p, char item_names[][32]) {         //3 пункт меню
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    for (int i = 0; i<MAX_ITEMS; i++) { //перебор
        int value = (*p).inventory[i]; //кол-во предмета
        int slot = i; //слот
        const char *name = item_names[(*p).inventory_id[i]]; //имя предмета
        printf("Слот %d: [%d] - %s, id = %d\n",slot,value,name, (*p).inventory_id[i]); //вывод 
    }
}


void put_item(Player *p) {             //4 пункт меню
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    printf("Введите индекс слота:\n");

    int index;
    if (scanf("%d", &index) != 1) {
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    } //защита от дурака

    printf("Введите id предмета:\n");
    int id;

    if (scanf("%d", &id) != 1) {
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    } //2 защита от дурака

    if ((index<MAX_ITEMS && index >= 0 ) && (id<MAX_ITEMS && id>=0)) {
        if ((*p).inventory_id[index] == id) {
            (*p).inventory[index] ++; //если айди предмета, который хотим добавить в слот совпадает с тем же айди, который уже есть, то +1
        }
        else {
            (*p).inventory[index] = 1; //иначе прошлое кол-во стирается
        }
        (*p).inventory_id[index] = id;
    }

    else {
        printf("Неверный индекс или айди\n");
        return;
    } //2 защита от дурака
}


void drop_item(Player *p) {       //5 пункт меню
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    printf("Введите индекс слота для выброса предмета:\n");
    int indexdrop;

    if (scanf("%d", &indexdrop) != 1) {
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    } //защита от дурака

    if (indexdrop<MAX_ITEMS && indexdrop>=0) {
        (*p).inventory[indexdrop] = 0;
        (*p).inventory_id[indexdrop] = 0;
    }
    else {
        printf("Неверный индекс слота\n");
    }//2 защита от дурака
}


void clear_trash(Player *p) {        //6 пункт меню
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    printf("Введите id предмета для очистки:\n");
    int id_trash;

    if (scanf("%d", &id_trash) != 1) {
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    }//защита от дурака

    int score = 0;
    if (id_trash>0 && id_trash<MAX_ITEMS){
        for (int i = 0; i<MAX_ITEMS;i++) {
            if ((*p).inventory_id[i]==id_trash){ //если айди совпадает с айди того, что хотим удалить
                (*p).inventory[i] = 0; //то удаляем
                printf("Удалён слот %d\n", i);
                score += 1;
                (*p).inventory_id[i]=0; //айди стал пустотой
            }
        }
        printf("Всего удалено %d слотов\n", score);
    }
    else {
        printf("Неверный id предмета\n");
        return;
    } //защита от дурака
}


void search_n_name(Player *p, char item_names[][32]) {
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    char search_name[32];
    printf("Введите название предмета: ");
    fgets(search_name, sizeof(search_name), stdin);
    search_name[strcspn(search_name, "\n")] = '\0';

    int search_id = 999999999;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(item_names[i], search_name) == 0) {
            search_id = i;
            break;
        }
    }

    if (search_id == 999999999) {
        printf("Предмета с идентичным названием отсутствует в каталоге\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if ((*p).inventory_id[i] == search_id && (*p).inventory[i] > 0) {
            printf("Слот %d: %s (id=%d, количество = %d)\n", i, item_names[search_id], search_id, (*p).inventory[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Предмет %s отсутствует в инвентаре\n", search_name);
    }
}