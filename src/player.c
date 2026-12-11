#include <stdio.h> //принты
#include <stdlib.h> //память
#include <string.h> //strcpy/strlen
#include "player.h" //коробка player и объявления функций


Player* create_player(void) { //создаём героя и возвращаем адрес его коробки
    Player *p = (Player*)malloc(sizeof(Player)); //берём память размером с коробку Player
                                                 //и кладём адрес в p
    if (p == NULL) {
        printf("ОШИБКА: Нехватка памяти!\n"); //память не дали, дальше смысла нет
        return NULL;
    }

    printf("Введите имя фермера: ");
    fgets((*p).name, 32, stdin); //читаем имя с клавы, до 32 символов, прямо в (*p).name
    (*p).name[strcspn((*p).name, "\n")] = '\0'; //заменяем enter на конец строки

    if (strlen((*p).name) == 0) { //если имя осталось пустым
        strcpy((*p).name, "Неизвестный"); //пусть будет неизвестным
    }

    (*p).hp = 100; //здоровье
    (*p).max_hp = 100; //максимум здоровья
    (*p).stamina = 50; //выносливость
    (*p).max_stamina = 50; //максимум выносливости
    (*p).gold = 0; //золото
    (*p).attack = 5; //атака
    (*p).defense = 2; //защита
    (*p).x = 0; //координата x
    (*p).y = 0; //координата y

    for (int i = 0; i < MAX_ITEMS; i++) { //пробегаем все слоты
        (*p).inventory[i] = 0; //количество предметов пока ноль
        (*p).inventory_id[i] = 0; //и айди предметов тоже ноль
    }

    (*p).activate_relic.type = relic_flag; //тип реликвии 0, то есть амулета нет
    strcpy((*p).activate_relic.name, "Отсутствует"); //имя амулета тоже честное

    (*p).stats = (Stats){0}; //обнуляем всю коробку статистики разом
    (*p).stats.min_floor_time = -1; //-1 значит рекорда этажа ещё нет
    (*p).stats.session_start = time(NULL); //запоминаем, когда началась сессия

    return p; //отдаём адрес игрока, пусть пользуется
}


Player* recreate_player(Player *p) { //пересоздание героя, в итоге отдаём то, что вернёт create_player()
    //принимает указатель на коробку игрока
    if (p != NULL) { //если персонаж уже есть, спрашиваем разрешения
        printf("Персонаж уже создан. Пересоздать? (1 - да; 0 - нет): ");
        int confirm;

        if (scanf("%d", &confirm) != 1) { //если ввели не число
            scanf("%*s");
            printf("Неверное значение\n");
            return p; //возвращаем всё как было
        }

        if (confirm != 1) { //не единица, значит человек передумал
            printf("Отмена.\n");
            return p; //возвращаем всё как было
        }
        delete_player(p); //старого героя стираем из памяти
    }

    getchar(); //съедаем enter, который остался перед вводом имени
    return create_player(); //фукнция создаёт нового игрока и отдаёт его адрес
}


void delete_player(Player *p) { //удаляем игрока и освобождаем память
    //принимает указатель на коробку игрока
    if (p == NULL) { //если внутри пусто, просто уходим
        return;
    }

    show_stats(p); //напоследок показываем стату
    free(p); //освобождаем память самой коробки игрока
    printf("Память структуры по адресу %p освобождена\n", (void*)p); //отчитываемся
}


void show_card(Player *p, char item_names[][32]) { //показываем карточку героя
    //принимает указатель на игрока и коробку с названиями предметов
    if (p == NULL) {
        printf("ОШИБКА: Персонажа нет...\n"); //защита, если в p вообще ничего нет
        return;
    }

    printf("\n Карточка персонажа: \n");
    printf("Имя: %s\n", (*p).name); //имя
    printf("Здоровье: %d/%d\n", (*p).hp, (*p).max_hp); //здоровье
    printf("Выносливость: %d/%d\n", (*p).stamina, (*p).max_stamina); //выносливость
    printf("Золото: %d\n", (*p).gold); //золото
    printf("Атака: %d\n", (*p).attack); //атака
    printf("Защита: %d\n", (*p).defense); //защита
    show_relic(p); //показываем реликвию
    printf("Координаты: [%d, %d]\n", (*p).x, (*p).y); //координаты
    printf("Инвентарь:\n");

    int flagg = 0; //флаг, нашли хоть что-то или нет
    for (int i = 0; i < MAX_ITEMS; i++) { //перебираем все слоты до MAX_ITEMS
        if ((*p).inventory[i] > 0) { //слот не пустой
            int id = (*p).inventory_id[i]; //запоминаем айди предмета
            printf("  Слот %d: %s (x%d)\n", i, item_names[id], (*p).inventory[i]); //выводим слот, имя
                                                                                   //и количество
            flagg = 1;
        }
    }

    if (flagg == 0) {
        printf(" (Пусто)\n"); //ничего не нашли, значит пусто
    }
}


void show_inventory(Player *p, char item_names[][32]) {         //3 пункт меню
    //принимает игрока и коробку с предметами
    if (p == NULL) { //защита, если коробка игрока почему-то пустая
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    for (int i = 0; i < MAX_ITEMS; i++) { //перебираем все слоты
        int value = (*p).inventory[i]; //сколько предмета лежит
        int slot = i; //номер слота
        const char *name = item_names[(*p).inventory_id[i]]; //имя предмета
        printf("Слот %d: [%d шт.] - %s, id = %d\n",slot,value,name, (*p).inventory_id[i]); //выводим строчку
    }
}


void put_item(Player *p) {             //16 пункт меню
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

    if (scanf("%d", &id) != 1) { //снова ждём число
        scanf("%*s");
        printf("Неверное значение\n");
        return;
    } //защита

    if ((index < MAX_ITEMS && index >= 0) && (id < MAX_ITEMS && id >= 0)) {
        if ((*p).inventory_id[index] == id) {
            (*p).inventory[index] ++; //айди совпал, значит просто добавляем ещё одну штуку
        }
        else {
            (*p).inventory[index] = 1; //иначе старое количество стираем и кладём один предмет
        }
        (*p).inventory_id[index] = id;
    }

    else {
        printf("Неверный индекс или айди\n");
        return;
    } //защита
}


void drop_item(Player *p) {       //4 пункт меню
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

    if (indexdrop < MAX_ITEMS && indexdrop >= 0) {
        (*p).inventory[indexdrop] = 0; //количество предмета стираем
        (*p).inventory_id[indexdrop] = 0; //и айди меняем на пустоту
    }
    else {
        printf("Неверный индекс слота\n");
    }//защита
}


void clear_trash(Player *p) {        //5 пункт меню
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
    if (id_trash > 0 && id_trash < MAX_ITEMS) {
        for (int i = 0; i < MAX_ITEMS; i++) {
            if ((*p).inventory_id[i] == id_trash) { //айди совпал с тем, что хотим удалить
                (*p).inventory[i] = 0; //значит слот чистим
                printf("Удалён слот %d\n", i);
                score += 1;
                (*p).inventory_id[i]=0; //айди тоже становится пустым
            }
        }
        printf("Всего удалено %d слотов\n", score);
    }

    else {
        printf("Неверный id предмета\n");
        return;
    } //защита
}


void search_n_name(Player *p, char item_names[][32]) { //поиск предмета по имени
    //принимает игрока и коробку с предметами

    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    char search_name[32]; //коробка под имя, которое будем искать
    printf("Введите название предмета: ");
    fgets(search_name, sizeof(search_name), stdin); //читаем имя с клавы
    search_name[strcspn(search_name, "\n")] = '\0'; //убираем лишний enter

    int search_id = 999999999; //айди пока огромный, чтобы было видно, что не нашли
    for (int i = 0; i < MAX_ITEMS; i++) { //перебираем каталог
        if (strcmp(item_names[i], search_name) == 0) { //имя совпало с введённым
            search_id = i; //запоминаем айди
            break;
        }
    }

    if (search_id == 999999999) { //айди так и не поменялся, значит такого предмета нет
        printf("Предмета с идентичным названием отсутствует в каталоге\n");
        return;
    }

    int found = 0; //флаг находки
    for (int i = 0; i < MAX_ITEMS; i++) { //снова бежим по слотам
        if ((*p).inventory_id[i] == search_id && (*p).inventory[i] > 0) { //айди совпал и предмета больше нуля
            printf("Слот %d: %s (id=%d, количество = %d)\n", i, item_names[search_id], search_id, (*p).inventory[i]);
            found = 1;
        }
    }

    if (!found) { //ничего не нашли, бывает
        printf("Предмет %s отсутствует в инвентаре\n", search_name);
    }
}


Relic get_random_relic(void) { //отдаём случайную коробку реликвии
    Relic random; //коробка с типом и именем
    random.type = (RelicEffect)(rand()%3+1); //получаем 1, 2 или 3, то есть кольцо, сапоги или камень
    if (random.type == relic_ring) { //выпало кольцо
        strcpy(random.name, "Кольцо жадности"); //подписываем
    }
    else if (random.type == relic_boots) { //выпали сапоги
        strcpy(random.name, "Сапоги скороходы"); //подписываем
    }
    else { //остался камень
        strcpy(random.name, "Камень тролля"); //подписываем
    }
    return random; //отдаём коробку Relic с типом и именем
}


void show_relic(Player *p) { //показываем реликвию
    //принимает игрока
    if (p == NULL) { //защита
        return;
    }

    if ((*p).activate_relic.type == relic_flag) { //тип равен флагу, значит амулета нет
        printf("Амулет: нет\n");
    }
    else {
        printf("Амулет: %s\n", (*p).activate_relic.name); //иначе берём имя из коробки Relic
    }
}


void chance_relic(Player *p) { //шанс на выпадение реликвии
    //принимает игрока
    if (p == NULL) { //защита
        return;
    }

    if ((rand() % 100) >= 20) { //выпало 20 и больше, значит реликвии не будет
        return;
    }

    Relic found = get_random_relic(); //берём случайную реликвию: её имя и тип
    printf("\nНашёл реликвию: %s\n", found.name); //выводим имя
    printf(" 1. Взять амулет\n");
    printf(" 2. Продать за 25 золота\n");
    printf("Выбор: ");
    int pick = 0;
    if (scanf("%d", &pick) != 1) { //защита, ждём только число
        scanf("%*s"); //чистим буфер
        pick = 2; //если непонятно, считаем что продаём
    }

    if (pick == 1) {
        (*p).activate_relic = found; //кладём находку в коробку игрока
        printf("Вы взяли %s\n", found.name);
    } else {
        (*p).gold += 25; //иначе добавляем золото в коробку
        printf("Вы продали амулет за 25 золота\n");
    }
}


void show_stats(Player *p) { //выводим статистику персонажа
    //принимает игрока
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }

    int current_session = (int)difftime(time(NULL), (*p).stats.session_start); //сколько секунд идёт текущая сессия
    int full_time = (*p).stats.total_play_time + current_session; //плюсуем прошлые сессии

    printf("\nСтатистика фермера %s:\n", (*p).name);
    printf("Сделано шагов в походах: %d\n", (*p).stats.steps);
    printf("Добыто ресурсов и кустов: %d\n", (*p).stats.resources_mined);
    printf("Убито монстров: %d\n", (*p).stats.monsters_killed);
    printf("Макс. глубина пещеры: %d\n", (*p).stats.max_depth);
    printf("Макс. нанесённый урон за удар: %d\n", (*p).stats.max_dmg_dealt);
    printf("Макс. полученный урон за удар: %d\n", (*p).stats.max_dmg_taken);

    if ((*p).stats.min_floor_time == -1) {
        printf("Рекорд скорости этажа: отсутствует\n");
    } else {
        printf("Рекорд скорости этажа: %d сек.\n", (*p).stats.min_floor_time);
    }

    printf("Общее время в игре: %d сек. (%d мин.)\n", full_time, full_time / 60);
}
