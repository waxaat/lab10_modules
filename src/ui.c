#include <stdio.h>
#include "ui.h"

void run_menu(LogEntry logs[], int count, int skipped) {
    (void)logs;
    printf("Каркас работает! Загружено: %d, битых строк: %d\n", count, skipped);
}
