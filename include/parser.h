#ifndef PARSER_H
#define PARSER_H
#include "log.h"

int load_logs(const char *filename, LogEntry logs[], int max_size, int *skipped);

#endif
