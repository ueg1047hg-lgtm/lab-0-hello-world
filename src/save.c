#include <stdio.h> //fopen, fprintf, fgets, sscanf
#include <stdlib.h> //malloc, free
#include <string.h> //strcpy, strcspn
#include <time.h> //time, localtime, strftime
#include "save.h" //коробки и объявления функций сохранения

const char* get_slot_filename(int slot) { //возвращает имя файла по номеру слота (1..3)
    //принимает номер слота
    if (slot == 1) return "slot1.sav";
    if (slot == 2) return "slot2.sav";
    if (slot == 3) return "slot3.sav";
    return "slot1.sav";
}


void print_one_slot(int slot) { //выводим инфу про один слот сохранения
    //принимает номер слота
    const char *fname = get_slot_filename(slot); //берём имя файла слота
    FILE *file = fopen(fname, "r"); //открываем файл на чтение
    if (file == NULL) { //файла нет
        printf("  [Слот %d]: ПУСТО!\n", slot);
        return;
    }

    char saved_date[32]; //сюда читаем дату и время сохранения
    char name[32]; //сюда имя фермера
    int day, hour, hp, max_hp, stamina, max_stamina, gold;

    if (fgets(saved_date, sizeof(saved_date), file) == NULL || //читаем дату
        fgets(name, sizeof(name), file) == NULL || //читаем имя
        fscanf(file, "%d %d %d %d %d %d %d", &day, &hour, &hp, &max_hp, &stamina, &max_stamina, &gold) != 7) { //читаем семь чисел
        printf("  [Слот %d]: ФАЙЛ ПОВРЕЖДЁН\n", slot); //файл битый, сообщаем
        fclose(file); //закрыли файл
        return;
    }

    saved_date[strcspn(saved_date, "\n")] = '\0'; //убираем enter из даты
    name[strcspn(name, "\n")] = '\0'; //и из имени
    fclose(file); //закрыли файл

    printf("  [Слот %d]: %s | День %d | Золото: %d | Сохранено: %s\n", slot, name, day, gold, saved_date); //показываем превью
}


void show_slots_preview(void) { //сканируем и выводим все три слота
    printf("\nСлоты сохранений:\n");
    for (int i = 1; i <= 3; i++) { //пробегаем слоты
        print_one_slot(i); //печатаем один слот
    }
}


int save_to_file(const char *filename, Player *p, GameTime *t) { //пишем данные в файл: 1 = успех, 0 = провал
    //принимает имя файла, коробку игрока и коробку времени
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет, некого сохранять...\n");
        return 0;
    }

    FILE *file = fopen(filename, "w"); //открываем файл на запись
    if (file == NULL) { //защита
        printf("ОШИБКА: Не удалось открыть файл %s для записи!\n", filename);
        return 0;
    }

    time_t now = time(NULL); //текущее время в секундах
    struct tm *tm_info = localtime(&now); //превращаем секунды в нормальную дату
    char date_buf[32]; //сюда собираем красивую строку даты
    strftime(date_buf, sizeof(date_buf), "%Y-%m-%d %H:%M", tm_info); //получаем год-месяц-день час:минута

    int current_session = (int)difftime(now, (*p).stats.session_start); //сколько секунд идёт текущая игра
    int total_time_to_save = (*p).stats.total_play_time + current_session; //складываем старое время и текущее

    fprintf(file, "%s\n", date_buf); //пишем дату сохранения
    fprintf(file, "%s\n", (*p).name); //пишем имя фермера

    fprintf(file, "%d %d %d %d %d %d %d %d %d %d %d\n", //пишем время мира и все статы из коробки игрока
            (*t).day, (*t).hour,
            (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina,
            (*p).gold, (*p).attack, (*p).defense, (*p).x, (*p).y);

    fprintf(file, "%d\n", (int)(*p).activate_relic.type); //пишем тип активного амулета
    fprintf(file, "%s\n", (*p).activate_relic.name); //и его имя

    for (int i = 0; i < MAX_ITEMS; i++) { //пробегаем до максимума предметов
        fprintf(file, "%d %d\n", (*p).inventory[i], (*p).inventory_id[i]); //пишем количество и айди из каждого слота
    }

    fprintf(file, "%d %d %d %d %d %d %d %d\n", //пишем всю коробку статистики Stats
            (*p).stats.steps,
            (*p).stats.resources_mined,
            (*p).stats.monsters_killed,
            (*p).stats.max_depth,
            (*p).stats.max_dmg_dealt,
            (*p).stats.max_dmg_taken,
            (*p).stats.min_floor_time,
            total_time_to_save);

    fclose(file); //закрыли файл
    printf("Игра успешно сохранена в %s!\n", filename);
    return 1; //успех
}


Player* load_from_file(const char *filename, Player *old_p, GameTime *t) { //загрузка из файла: успех = новый игрок, провал = old_p
    //принимает имя файла, старого игрока и коробку времени
    FILE *file = fopen(filename, "r"); //открываем файл на чтение
    if (file == NULL) { //защита
        printf("ОШИБКА: Файл сохранения %s не найден!\n", filename);
        return old_p; //возвращаем старого героя без изменений
    }

    Player *new_p = (Player*)malloc(sizeof(Player)); //берём память под нового игрока
    if (new_p == NULL) { //память не дали
        printf("ОШИБКА: Нехватка памяти при загрузке!\n");
        fclose(file); //закрыли файл
        return old_p;
    }

    char date_buf[32]; //временный буфер, чтобы пропустить строку с датой
    if (fgets(date_buf, sizeof(date_buf), file) == NULL || //читаем дату
        fgets((*new_p).name, 32, file) == NULL) { //читаем имя прямо в новую коробку игрока
        printf("ОШИБКА: Файл %s повреждён (ошибка чтения заголовка)!\n", filename);
        free(new_p); //файл битый, чистим память
        fclose(file); //закрыли файл
        return old_p;
    }
    (*new_p).name[strcspn((*new_p).name, "\n")] = '\0'; //меняем enter на конец строки

    int day, hour; //временные переменные под время мира
    if (fscanf(file, "%d %d %d %d %d %d %d %d %d %d %d", //читаем одиннадцать чисел
               &day, &hour,
               &(*new_p).hp, &(*new_p).max_hp, &(*new_p).stamina, &(*new_p).max_stamina,
               &(*new_p).gold, &(*new_p).attack, &(*new_p).defense, &(*new_p).x, &(*new_p).y) != 11) {
        printf("ОШИБКА: Файл %s повреждён (ошибка характеристик)!\n", filename);
        free(new_p); //чистим память
        fclose(file); //закрыли файл
        return old_p;
    }

    int relic_type_int; //временная переменная под тип реликвии
    if (fscanf(file, "%d\n", &relic_type_int) != 1 || //читаем тип
        fgets((*new_p).activate_relic.name, 32, file) == NULL) { //читаем имя реликвии
        printf("ОШИБКА: Файл %s повреждён (ошибка реликвии)!\n", filename);
        free(new_p); //чистим память
        fclose(file); //закрыли файл
        return old_p;
    }
    (*new_p).activate_relic.type = (RelicEffect)relic_type_int; //записываем тип в коробку реликвии
    (*new_p).activate_relic.name[strcspn((*new_p).activate_relic.name, "\n")] = '\0'; //убираем enter

    for (int i = 0; i < MAX_ITEMS; i++) { //пробегаем десять слотов инвентаря
        if (fscanf(file, "%d %d", &(*new_p).inventory[i], &(*new_p).inventory_id[i]) != 2) { //читаем количество и айди
            printf("ОШИБКА: Файл %s повреждён (ошибка инвентаря)!\n", filename);
            free(new_p); //чистим память
            fclose(file); //закрыли файл
            return old_p;
        }
    }

    if (fscanf(file, "%d %d %d %d %d %d %d %d", //читаем восемь показателей в коробку Stats
               &(*new_p).stats.steps,
               &(*new_p).stats.resources_mined,
               &(*new_p).stats.monsters_killed,
               &(*new_p).stats.max_depth,
               &(*new_p).stats.max_dmg_dealt,
               &(*new_p).stats.max_dmg_taken,
               &(*new_p).stats.min_floor_time,
               &(*new_p).stats.total_play_time) != 8) {
        printf("ОШИБКА: Файл %s повреждён (ошибка статистики)!\n", filename);
        free(new_p); //чистим память
        fclose(file); //закрыли файл
        return old_p;
    }

    fclose(file); //закрыли файл

    if (old_p != NULL) { //старый персонаж был создан в этой сессии
        delete_player(old_p); //удаляем его и освобождаем память
    }

    (*t).day = day; //записываем день в коробку времени
    (*t).hour = hour; //и час

    (*new_p).stats.session_start = time(NULL); //засекаем старт новой сессии

    printf("Персонаж %s успешно загружен из %s!\n", (*new_p).name, filename);
    return new_p; //отдаём адрес нового игрока
}


void save_game_menu(Player *p, GameTime *t) { //меню выбора слота 1-3 для сохранения
    //принимает игрока и коробку времени
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    show_slots_preview(); //показываем три слота
    printf("Выберите слот для сохранения (1,2 или 3; 0 - отмена): ");
    int slot;
    if (scanf("%d", &slot) != 1) { //ввели не число
        scanf("%*s"); //чистим буфер
        printf("Неверное значение!\n");
        return;
    } //защита

    if (slot == 0) { //отмена
        printf("Отмена сохранения.\n");
        return;
    }

    if (slot < 1 || slot > 3) { //слот не от 1 до 3
        printf("Нет такого слота!\n");
        return;
    } //вторая защита
    save_to_file(get_slot_filename(slot), p, t); //пишем в нужный слот
}


Player* load_game_menu(Player *old_p, GameTime *t) { //меню выбора слота 1-3 для загрузки, отдаём адрес игрока
    //принимает старого игрока и коробку времени
    show_slots_preview(); //показываем три слота
    printf("Выберите слот для загрузки (1-3, 0 - отмена): ");
    int slot;
    if (scanf("%d", &slot) != 1) { //ввели не число
        scanf("%*s"); //чистим буфер
        printf("Неверное значение!\n");
        return old_p;
    } //защита

    if (slot == 0) { //отмена
        printf("Отмена загрузки.\n");
        return old_p;
    }

    if (slot < 1 || slot > 3) { //слот не от 1 до 3
        printf("Нет такого слота!\n");
        return old_p;
    } //вторая защита
    return load_from_file(get_slot_filename(slot), old_p, t); //читаем из нужного слота
}
