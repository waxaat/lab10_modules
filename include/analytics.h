#ifndef ANALYTICS_H
#define ANALYTICS_H
#include "log.h"

int filter_logs(const LogEntry src[], int src_count, LogEntry dst[], const char *level, int code, int start_h, int end_h);
void calc_hourly_stats(const LogEntry logs[], int count, int info[24], int warn[24], int err[24]);
int get_top_errors(const LogEntry logs[], int count, ErrorStat top[], int max_top);

#endif
