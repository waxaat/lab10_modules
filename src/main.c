#include <stdio.h>
#include "log.h"
#include "parser.h"
#include "ui.h"

int main(void) {
    LogEntry logs[MAX_LOGS];
    int skipped = 0;
    int count = load_logs("data/server.log", logs, MAX_LOGS, &skipped);

    if (count <= 0) {
        printf("Ошибка загрузки логов.\n");
        return 1;
    }

    run_menu(logs, count, skipped);
    return 0;
}
