#include <stdio.h> //fopen, fprintf, fgets, sscanf
#include <stdlib.h> //malloc, free
#include <string.h> //strcpy, strcspn
#include <time.h> //time, localtime, strftime
#include "save.h" //save.h для работы функций

const char* get_slot_filename(int slot) { //возвращает имя файла по номеру слота (1..3)
    //принимает номер слота
    if (slot == 1) return "slot1.sav";
    if (slot == 2) return "slot2.sav";
    if (slot == 3) return "slot3.sav";
}


void print_one_slot(int slot) { //выводит инфу про один слот сохранения
    //принимает номер слота
    const char *fname = get_slot_filename(slot); //берём имя файла слота
    FILE *file = fopen(fname, "r"); //открываем файл в формате чтения (read)
    if (file == NULL) { //если файла нет
        printf("  [Слот %d]: ПУСТО!\n", slot);
        return;
    }

    char saved_date[32]; //массив под дату и время сохранения
    char name[32]; //массив под имя фермера
    int day, hour, hp, max_hp, stamina, max_stamina, gold;

    if (fgets(saved_date, sizeof(saved_date), file) == NULL || //читаем дату из файла
        fgets(name, sizeof(name), file) == NULL || //читаем имя из файла
        fscanf(file, "%d %d %d %d %d %d %d", &day, &hour, &hp, &max_hp, &stamina, &max_stamina, &gold) != 7) { //читаем 7 чисел
        printf("  [Слот %d]: ФАЙЛ ПОВРЕЖДЁН\n", slot); //защита от битого файла
        fclose(file); //закрыли файл
        return;
    }

    saved_date[strcspn(saved_date, "\n")] = '\0'; //убираем enter из даты
    name[strcspn(name, "\n")] = '\0'; //убираем enter из имени
    fclose(file); //закрыли файл

    printf("  [Слот %d]: %s | День %d | Золото: %d | Сохранено: %s\n", slot, name, day, gold, saved_date); //вывод превью
}


void show_slots_preview(void) { //сканирует и выводит все 3 слота
    printf("\nСлоты сохранений:\n");
    for (int i = 1; i <= 3; i++) { //перебор
        print_one_slot(i); //вызываем функцию вывода одного слота
    }
}


int save_to_file(const char *filename, Player *p, GameTime *t) { //записывает данные в файл (успех = 1, провал = 0)
    //принимает имя файла, коробку игрока, коробку времени
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет, некого сохранять...\n");
        return 0;
    }

    FILE *file = fopen(filename, "w"); //открыли файл в формате записи (Write)
    if (file == NULL) { //защита
        printf("ОШИБКА: Не удалось открыть файл %s для записи!\n", filename);
        return 0;
    }

    time_t now = time(NULL); //текущее время в секундах
    struct tm *tm_info = localtime(&now); //переводим секунды в нормальную дату и время
    char date_buf[32]; //массив под красивую строку даты
    strftime(date_buf, sizeof(date_buf), "%Y-%m-%d %H:%M", tm_info); //записываем год-месяц-день час:минута

    int current_session = (int)difftime(now, (*p).stats.session_start); //сколько секунд длится текущая игра
    int total_time_to_save = (*p).stats.total_play_time + current_session; //складываем старое время и текущее

    fprintf(file, "%s\n", date_buf); //пишем дату сохранения в файл
    fprintf(file, "%s\n", (*p).name); //пишем имя фермера в файл

    fprintf(file, "%d %d %d %d %d %d %d %d %d %d %d\n", //пишем время мира и все статы из коробки игрока
            (*t).day, (*t).hour,
            (*p).hp, (*p).max_hp, (*p).stamina, (*p).max_stamina,
            (*p).gold, (*p).attack, (*p).defense, (*p).x, (*p).y);

    fprintf(file, "%d\n", (int)(*p).activate_relic.type); //пишем тип активного амулета
    fprintf(file, "%s\n", (*p).activate_relic.name); //пишем имя активного амулета

    for (int i = 0; i < MAX_ITEMS; i++) { //перебор до макс предметов
        fprintf(file, "%d %d\n", (*p).inventory[i], (*p).inventory_id[i]); //пишем кол-во и айди предмета из каждого слота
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
    return 1; //возвращаем 1
}


Player* load_from_file(const char *filename, Player *old_p, GameTime *t) { //загрузка из файла (успех = адрес нового игрока, провал = old_p)
    //принимает имя файла, старого игрока, коробку времени
    FILE *file = fopen(filename, "r"); //открыли файл в формате чтения (Read)
    if (file == NULL) { //защита
        printf("ОШИБКА: Файл сохранения %s не найден!\n", filename);
        return old_p; //возвращаем старого героя без изменений
    }

    Player *new_p = (Player*)malloc(sizeof(Player)); //выделяем память под нового игрока в куче
    if (new_p == NULL) { //защита на память
        printf("ОШИБКА: Нехватка памяти при загрузке!\n");
        fclose(file); //закрыли файл
        return old_p;
    }

    char date_buf[32]; //временный буфер для пропуска строки с датой
    if (fgets(date_buf, sizeof(date_buf), file) == NULL || //читаем дату
        fgets((*new_p).name, 32, file) == NULL) { //читаем имя в новую коробку игрока
        printf("ОШИБКА: Файл %s повреждён (ошибка чтения заголовка)!\n", filename);
        free(new_p); //чистим память, раз файл битый
        fclose(file); //закрыли файл
        return old_p;
    }
    (*new_p).name[strcspn((*new_p).name, "\n")] = '\0'; //меняем enter на \0

    int day, hour; //временные переменные для времени мира
    if (fscanf(file, "%d %d %d %d %d %d %d %d %d %d %d", //читаем 11 чисел в новую коробку игрока
               &day, &hour,
               &(*new_p).hp, &(*new_p).max_hp, &(*new_p).stamina, &(*new_p).max_stamina,
               &(*new_p).gold, &(*new_p).attack, &(*new_p).defense, &(*new_p).x, &(*new_p).y) != 11) {
        printf("ОШИБКА: Файл %s повреждён (ошибка характеристик)!\n", filename);
        free(new_p); //чистим память
        fclose(file); //закрыли файл
        return old_p;
    }

    int relic_type_int; //временная переменная под тип реликвии
    if (fscanf(file, "%d\n", &relic_type_int) != 1 || //читаем тип реликвии
        fgets((*new_p).activate_relic.name, 32, file) == NULL) { //читаем имя реликвии
        printf("ОШИБКА: Файл %s повреждён (ошибка реликвии)!\n", filename);
        free(new_p); //чистим память
        fclose(file); //закрыли файл
        return old_p;
    }
    (*new_p).activate_relic.type = (RelicEffect)relic_type_int; //записываем тип в коробку реликвии
    (*new_p).activate_relic.name[strcspn((*new_p).activate_relic.name, "\n")] = '\0'; //убираем enter

    for (int i = 0; i < MAX_ITEMS; i++) { //перебор по 10 слотам инвентаря
        if (fscanf(file, "%d %d", &(*new_p).inventory[i], &(*new_p).inventory_id[i]) != 2) { //читаем кол-во и айди
            printf("ОШИБКА: Файл %s повреждён (ошибка инвентаря)!\n", filename);
            free(new_p); //чистим память
            fclose(file); //закрыли файл
            return old_p;
        }
    }

    if (fscanf(file, "%d %d %d %d %d %d %d %d", //читаем 8 показателей статистики в коробку Stats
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

    if (old_p != NULL) { //если старый персонаж был создан в этой сессии
        delete_player(old_p); //удаляем старого героя и освобождаем его память
    }

    (*t).day = day; //записываем день в коробку времени
    (*t).hour = hour; //записываем час в коробку времени
    (*new_p).stats.session_start = time(NULL); //засекаем время старта новой сессии

    printf("Персонаж %s успешно загружен из %s!\n", (*new_p).name, filename);
    return new_p; //возвращаем адрес нового игрока
}


void save_game_menu(Player *p, GameTime *t) { //меню выбора слота 1-3 для сохранения
    //принимает игрока, коробку времени
    if (p == NULL) { //защита
        printf("ОШИБКА: Персонажа нет...\n");
        return;
    }
    show_slots_preview(); //показываем 3 слота
    printf("Выберите слот для сохранения (1-3, 0 - отмена): ");
    int slot;
    if (scanf("%d", &slot) != 1) { //если ввели не число
        scanf("%*s"); //очистка буфера
        printf("Неверное значение!\n");
        return;
    } //защита
    if (slot == 0) { //если отмена
        printf("Отмена сохранения.\n");
        return;
    }
    if (slot < 1 || slot > 3) { //если слот не от 1 до 3
        printf("Нет такого слота!\n");
        return;
    } //2 защита
    save_to_file(get_slot_filename(slot), p, t); //вызываем функцию записи в нужный слот
}


Player* load_game_menu(Player *old_p, GameTime *t) { //меню выбора слота 1-3 для загрузки (возвращает адрес игрока)
    //принимает старого игрока, коробку времени
    show_slots_preview(); //показываем 3 слота
    printf("Выберите слот для загрузки (1-3, 0 - отмена): ");
    int slot;
    if (scanf("%d", &slot) != 1) { //если ввели не число
        scanf("%*s"); //очистка буфера
        printf("Неверное значение!\n");
        return old_p;
    } //защита
    if (slot == 0) { //если отмена
        printf("Отмена загрузки.\n");
        return old_p;
    }
    if (slot < 1 || slot > 3) { //если слот не от 1 до 3
        printf("Нет такого слота!\n");
        return old_p;
    } //2 защита
    return load_from_file(get_slot_filename(slot), old_p, t); //вызываем функцию загрузки из нужного слота
}
