#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
#include "analytics.h"

static int read_int(const char *prompt, int min, int max) {
    char buf[64];
    int val;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return min;
        if (sscanf(buf, "%d", &val) == 1 && val >= min && val <= max) {
            return val;
        }
        printf("Ошибка ввода! Введите целое число от %d до %d.\n", min, max);
    }
}

static void print_bars(FILE *out, int count, int max_val) {
    int width = 20;
    int bars = (max_val > 0) ? (count * width / max_val) : 0;
    if (count > 0 && bars == 0) bars = 1;
    for (int i = 0; i < bars; i++) fprintf(out, "█");
}

static void render_hourly_stats(FILE *out, const LogEntry logs[], int count) {
    int info[24], warn[24], err[24];
    calc_hourly_stats(logs, count, info, warn, err);

    int max_total = 0;
    int peak_hour = -1;
    int max_err = -1;

    for (int h = 0; h < 24; h++) {
        int total = info[h] + warn[h] + err[h];
        if (total > max_total) max_total = total;
        if (err[h] > max_err) {
            max_err = err[h];
            peak_hour = h;
        }
    }

    fprintf(out, "\nчас | INFO | WARN | ERROR | всего | график\n");
    fprintf(out, "----+------+------+-------+-------+---------------------\n");
    for (int h = 0; h < 24; h++) {
        int total = info[h] + warn[h] + err[h];
        if (total == 0) continue;
        fprintf(out, "%02d  | %-4d | %-4d | %-5d | %-5d | ", h, info[h], warn[h], err[h], total);
        print_bars(out, total, max_total);
        fprintf(out, "\n");
    }

    ErrorStat top[5];
    int top_cnt = get_top_errors(logs, count, top, 5);
    if (peak_hour != -1 && max_err > 0) {
        fprintf(out, "\nпик %02d часов (ошибок: %d)", peak_hour, max_err);
        if (top_cnt > 0) fprintf(out, ", частый сбой: %s", top[0].message);
        fprintf(out, "\n");
    } else {
        fprintf(out, "\nОшибок за выбранный период не зафиксировано.\n");
    }
}

static void show_top_errors(const LogEntry logs[], int count) {
    ErrorStat top[5];
    int n = get_top_errors(logs, count, top, 5);
    printf("\n┌─── ТОП-5 ЧАСТЫХ СБОЕВ ─────────────────────────┐\n");
    if (n == 0) {
        printf("│ Ошибок (ERROR) в журнале не найдено.           │\n");
    } else {
        for (int i = 0; i < n; i++) {
            printf("│ %d. %-35.35s (%3d) │\n", i + 1, top[i].message, top[i].count);
        }
    }
    printf("└────────────────────────────────────────────────┘\n");
}

static void show_filtered(const LogEntry logs[], int count) {
    printf("\nУровень: 1-ALL, 2-INFO, 3-WARN, 4-ERROR\n");
    int lvl_choice = read_int("Выберите уровень: ", 1, 4);
    const char *levels[] = {"ALL", "INFO", "WARN", "ERROR"};

    int code = read_int("Код ошибки (например 500, или -1 для всех): ", -1, 999);
    int start_h = read_int("Начальный час (0-23, или -1 без фильтра): ", -1, 23);
    int end_h = 23;
    if (start_h != -1) {
        end_h = read_int("Конечный час (0-23): ", start_h, 23);
    }

    LogEntry filtered[MAX_LOGS];
    int found = filter_logs(logs, count, filtered, levels[lvl_choice - 1], code, start_h, end_h);

    printf("\nНайдено записей: %d\n", found);
    for (int i = 0; i < found; i++) {
        printf("%02d:%02d:%02d [%-5s] %d %s\n",
               filtered[i].hour, filtered[i].minute, filtered[i].second,
               filtered[i].level, filtered[i].code, filtered[i].message);
    }
}

static void save_summary(const LogEntry logs[], int count, int skipped) {
    FILE *f = fopen("summary.txt", "w");
    if (!f) {
        printf("Ошибка: не удалось создать summary.txt\n");
        return;
    }
    fprintf(f, "СВОДКА ЖУРНАЛА СЕРВЕРА (записей: %d, пропущено битых: %d)\n", count, skipped);
    render_hourly_stats(f, logs, count);

    ErrorStat top[5];
    int n = get_top_errors(logs, count, top, 5);
    fprintf(f, "\nТОП-5 СБОЕВ:\n");
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d. %s — %d шт.\n", i + 1, top[i].message, top[i].count);
    }
    fclose(f);
    printf("\nОтчет успешно сохранен в файл summary.txt!\n");
}

void run_menu(LogEntry logs[], int count, int skipped) {
    while (1) {
        printf("\n┌────────────────────────────────────────────────┐\n");
        printf("│ АНАЛИЗАТОР ЛОГОВ (записей: %-4d | битых: %-4d) │\n", count, skipped);
        printf("├────────────────────────────────────────────────┤\n");
        printf("│ 1. Статистика по часам и пик сбоев             │\n");
        printf("│ 2. Топ-5 самых частых ошибок                   │\n");
        printf("│ 3. Фильтрация журнала                          │\n");
        printf("│ 4. Сохранить сводку в summary.txt              │\n");
        printf("│ 0. Выход                                       │\n");
        printf("└────────────────────────────────────────────────┘\n");

        int choice = read_int("Ваш выбор: ", 0, 4);
        switch (choice) {
            case 1: render_hourly_stats(stdout, logs, count); break;
            case 2: show_top_errors(logs, count); break;
            case 3: show_filtered(logs, count); break;
            case 4: save_summary(logs, count, skipped); break;
            case 0: printf("Выход из программы.\n"); return;
        }
    }
}
