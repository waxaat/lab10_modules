#include <string.h>
#include "analytics.h"

int filter_logs(const LogEntry src[], int src_count, LogEntry dst[], const char *level, int code, int start_h, int end_h) {
    int k = 0;
    for (int i = 0; i < src_count; i++) {
        if (strcmp(level, "ALL") != 0 && strcmp(src[i].level, level) != 0) continue;
        if (code != -1 && src[i].code != code) continue;
        if (start_h != -1 && (src[i].hour < start_h || src[i].hour > end_h)) continue;
        dst[k++] = src[i];
    }
    return k;
}

void calc_hourly_stats(const LogEntry logs[], int count, int info[24], int warn[24], int err[24]) {
    for (int h = 0; h < 24; h++) { info[h] = 0; warn[h] = 0; err[h] = 0; }
    for (int i = 0; i < count; i++) {
        int h = logs[i].hour;
        if (h < 0 || h >= 24) continue;
        if (strcmp(logs[i].level, "INFO") == 0) info[h]++;
        else if (strcmp(logs[i].level, "WARN") == 0) warn[h]++;
        else if (strcmp(logs[i].level, "ERROR") == 0) err[h]++;
    }
}

int get_top_errors(const LogEntry logs[], int count, ErrorStat top[], int max_top) {
    ErrorStat all[MAX_LOGS];
    int unique = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(logs[i].level, "ERROR") != 0) continue;
        int found = -1;
        for (int j = 0; j < unique; j++) {
            if (strcmp(all[j].message, logs[i].message) == 0) { found = j; break; }
        }
        if (found != -1) all[found].count++;
        else if (unique < MAX_LOGS) {
            strcpy(all[unique].message, logs[i].message);
            all[unique].count = 1;
            unique++;
        }
    }
    for (int i = 0; i < unique - 1; i++) {
        for (int j = 0; j < unique - i - 1; j++) {
            if (all[j].count < all[j + 1].count) {
                ErrorStat tmp = all[j]; all[j] = all[j + 1]; all[j + 1] = tmp;
            }
        }
    }
    int res = (unique < max_top) ? unique : max_top;
    for (int i = 0; i < res; i++) top[i] = all[i];
    return res;
}

