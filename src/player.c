#include <stdio.h> //принты
#include <stdlib.h> //память
#include <string.h> //strcpy/strlen
#include "player.h" //структура player.h


Player* create_player(void) { // возвращает адрес на игрока
    Player *p = (Player*)malloc(sizeof(Player)); //выделяем память с sizeof(Player) байт с адресом на Player
                                                 //и записываем адрес в p
    if (p == NULL) {
        printf("ОШИБКА: Нехватка памяти!\n"); //проверка на память
        return NULL;
    }

    printf("Введите имя фермера: ");
    fgets((*p).name, 32, stdin); //записываем с клавы для имени до 32 символов в (*p).name
    (*p).name[strcspn((*p).name, "\n")] = '\0'; //меняем enter на \0

    if (strlen((*p).name) == 0) { //если имя пустое
        strcpy((*p).name, "Неизвестный"); //то оно становится неизвестным
    }

    (*p).hp = 100; //хп
    (*p).max_hp = 100; //макс хп
    (*p).stamina = 50; //стамина
    (*p).max_stamina = 50; //макс стамина
    (*p).gold = 0; //золото
    (*p).attack = 5; //атака
    (*p).defense = 2; //защита
    (*p).x = 0; //координаны x
    (*p).y = 0; // координаты y

    for (int i = 0; i < MAX_ITEMS; i++) { //перебор
        (*p).inventory[i] = 0; //очищаем кол-во предметов
        (*p).inventory_id[i] = 0; //очищаем айди предметов
    }

    (*p).activate_relic.type = relic_flag; //тип реликвии 0, т.е. нет амулета
    strcpy((*p).activate_relic.name, "Отсутствует"); //копируем имя амулета как "отсутствует"

    (*p).stats = (Stats){0}; // обнуляем всю стату
    (*p).stats.min_floor_time = -1; // -1 - рекорда этажа нет
    (*p).stats.session_start = time(NULL); // запись времени сессии

    return p; // Возвращаем адрес игрока после создания
}


Player* recreate_player(Player *p) { // пересоздание героя, возвращает create_player(), который возвращает адрес на игрока
    //принимает игрока
    if (p != NULL) { // если персонаж уже есть
        printf("Персонаж уже создан. Пересоздать? (1 - да; 0 - нет): ");
        int confirm;

        if (scanf("%d", &confirm) != 1) { // защита
            scanf("%*s");
            printf("Неверное значение\n");
            return p; // возвращаем всё как было
        }

        if (confirm != 1) { // если нажали не 1
            printf("Отмена.\n");
            return p; // возвращаем всё как было
        }
        delete_player(p); // удаляем старого из памяти
    }

    getchar(); // съедаем символ Enter перед вводом имени в create_player
    return create_player(); // фукнция создать игрока
}


void delete_player(Player *p) { //удаляет игрока + освобождает память
    //принимает указатель на коробку игрока
    if (p == NULL) { //если пустой то пропускаем
        return;
    }
    show_stats(p); //вывод статы перед удалением
    free(p); //освобождаем память для коробки игрока
    printf("Память структуры по адресу %p освобождена\n", (void*)p); //отчёт
}


void show_card(Player *p, char item_names[][32]) { //показ карточки героя
    //принимает указатель игрока/название предметов
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n"); //защита, если в p просто ничего нет
        return;
    }

    printf("\n Карточка персонажа: \n");
    printf("Имя: %s\n", (*p).name); //имя
    printf("Здоровье: %d/%d\n", (*p).hp, (*p).max_hp); //здоровье
    printf("Выносливость: %d/%d\n", (*p).stamina, (*p).max_stamina); //стамина
    printf("Золото: %d\n", (*p).gold); //золото
    printf("Атака: %d\n", (*p).attack); //атака
    printf("Защита: %d\n", (*p).defense); //защита
    show_relic(p); //показываем реликвию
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
    //принимает игрока, предметы
    if (p == NULL) { //защита если почему то пустая коробка
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    for (int i = 0; i<MAX_ITEMS; i++) { //перебор до макс предметов
        int value = (*p).inventory[i]; //кол-во предмета
        int slot = i; //слот
        const char *name = item_names[(*p).inventory_id[i]]; //имя предмета
        printf("Слот %d: [%d шт.] - %s, id = %d\n",slot,value,name, (*p).inventory_id[i]); //вывод 
    }
}


void put_item(Player *p) {             //4 пункт меню
    //принимает игрока
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    printf("Введите индекс слота:\n");
    int index;

    if (scanf("%d", &index) != 1) { //если ввели не число
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    } //защита

    printf("Введите id предмета:\n");
    int id;

    if (scanf("%d", &id) != 1) { //если ввели не число
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    } //защита

    if ((index<MAX_ITEMS && index >= 0 ) && (id<MAX_ITEMS && id>=0)) {
        if ((*p).inventory_id[index] == id) {
            (*p).inventory[index] ++; //если айди предмета, который хотим добавить в слот совпадает с тем же айди, который уже есть, то +1
        }
        else {
            (*p).inventory[index] = 1; //иначе прошлое кол-во стирается и добавляется 1 предмет
        }
        (*p).inventory_id[index] = id;
    }

    else {
        printf("Неверный индекс или айди\n");
        return;
    } //защита
}


void drop_item(Player *p) {       //5 пункт меню
    //принимает игрока

    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    printf("Введите индекс слота для выброса предмета:\n");
    int indexdrop;

    if (scanf("%d", &indexdrop) != 1) { //если ввели не число
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    } //защита

    if (indexdrop<MAX_ITEMS && indexdrop>=0) {
        (*p).inventory[indexdrop] = 0; //стираем кол-во предмета
        (*p).inventory_id[indexdrop] = 0; //и меняем айди на пустоту
    }
    else {
        printf("Неверный индекс слота\n");
    }//защита
}


void clear_trash(Player *p) {        //6 пункт меню
    //принимает игрока

    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    printf("Введите id предмета для очистки:\n");
    int id_trash;

    if (scanf("%d", &id_trash) != 1) { //если ввели не число
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    }//защита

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
    } //защита
}


void search_n_name(Player *p, char item_names[][32]) { //поиск по имени
    //принимает игрока, предметы

    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    char search_name[32]; //создаём массив с именем
    printf("Введите название предмета: ");
    fgets(search_name, sizeof(search_name), stdin); //вводим имя с клавы
    search_name[strcspn(search_name, "\n")] = '\0'; //убираем лишний символ

    int search_id = 999999999; //айди пока гигантский чтобы работало
    for (int i = 0; i < MAX_ITEMS; i++) { //перебор по константе
        if (strcmp(item_names[i], search_name) == 0) { //если совпадает имя предмета с тем именем которое ввёл человек
            search_id = i; //записываем айди
            break;
        }
    }

    if (search_id == 999999999) { //если айди так и не изменился
        printf("Предмета с идентичным названием отсутствует в каталоге\n");
        return;
    }

    int found = 0; //флаг находки
    for (int i = 0; i < MAX_ITEMS; i++) { //перебор по константе
        if ((*p).inventory_id[i] == search_id && (*p).inventory[i] > 0) { //если айди в инвентаре == айди того что нашли И в инвентаре больше 0 по кол-ву
            printf("Слот %d: %s (id=%d, количество = %d)\n", i, item_names[search_id], search_id, (*p).inventory[i]);
            found = 1;
        }
    }

    if (!found) { //если ничего не нашлось к сожалению
        printf("Предмет %s отсутствует в инвентаре\n", search_name);
    }
}


Relic get_random_relic(void) { //возвращает коробку реликвии
    Relic random; //коробка с типом и именем
    random.type = (RelicEffect)(rand()%3+1); //присваивает 0, 1 или 2, с учётом +1: 1 или 2 или 3(тип либо кольцо/сапоги/камень благодаря enum)
    if (random.type == relic_ring) { //если тип совпал с кольцом
        strcpy(random.name, "Кольцо жадности"); //присваиваем имя
    }
    else if (random.type == relic_boots) { //если тип совпал с сапогами
        strcpy(random.name, "Сапоги скороходы"); //присваиваем имя
    }
    else { //оставшееся - камень
        strcpy(random.name, "Камень тролля"); //присваиваем имя
    }
    return random; //возвращаем коробку Relic с типом и именем
}


void show_relic(Player *p) { //показать реликвию
    //принимает игрока
    if (p == NULL){ //защита
        return;
    }
    if ((*p).activate_relic.type ==relic_flag) { //если тип в коробке игрока(который обращается к коробке Relic, в котором находится тип,
                                                //которого пока нет) == флагу в relicEffect(который равен 0)
        printf("Амулет: нет\n");
    }
    else {
        printf("Амулет: %s\n", (*p).activate_relic.name); //берём имя с Relic
    }
}


void chance_relic(Player *p) { //шанс на выпадение реликвии
    //принимает игрока
    if (p == NULL) { //защита
        return;
    }
    if ((rand() % 100) >= 20) { //от 0 до 20
        return;
    }

    Relic found = get_random_relic(); //случайная реликвия: её имя и тип
    printf("\nНашёл реликвию: %s\n", found.name); //выводит имя
    printf(" 1. Взять амулет\n");
    printf(" 2. Продать за 25 золота\n");
    printf("Выбор: ");
    int pick = 0;
    if (scanf("%d", &pick) != 1) { //защита, только число
        scanf("%*s"); //очистка буфера
        pick = 2; //продажа
    }
    if (pick == 1) {
        (*p).activate_relic = found; // кидаем в коробку
        printf("Вы взяли %s\n", found.name);
    } else {
        (*p).gold += 25; //добавили в коробку
        printf("Вы продали амулет за 25 золота\n");
    }
}


void show_stats(Player *p) { //вывод статистики персонажа
    // принимает игрока
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    int current_session = (int)difftime(time(NULL), (*p).stats.session_start); // сколько секунд идёт сессия
    int full_time = (*p).stats.total_play_time + current_session; // общее время с учётом прошлых сессий

    printf("\nСтатистика фермера %s:\n", (*p).name);
    printf("Сделано шагов в походах: %d\n", (*p).stats.steps);
    printf("Добыто ресурсов и кустов: %d\n", (*p).stats.resources_mined);
    printf("Убито монстров: %d\n", (*p).stats.monsters_killed);
    printf("Максимальная глубина пещеры: %d\n", (*p).stats.max_depth);
    printf("Макс. нанесённый урон за удар: %d\n", (*p).stats.max_dmg_dealt);
    printf("Макс. полученный урон за удар: %d\n", (*p).stats.max_dmg_taken);

    if ((*p).stats.min_floor_time == -1) {
        printf("Рекорд скорости этажа: отсутствует\n");
    } else {
        printf("Рекорд скорости этажа: %d сек.\n", (*p).stats.min_floor_time);
    }

    printf("Общее время в игре: %d сек. (%d мин.)\n", full_time, full_time / 60);
}
