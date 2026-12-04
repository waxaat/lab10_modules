#ifndef LOG_H
#define LOG_H

#define MAX_LOGS 1000
#define MAX_MSG_LEN 128

typedef struct {
    int hour;
    int minute;
    int second;
    char level[16];
    int code;
    char message[MAX_MSG_LEN];
} LogEntry;

typedef struct {
    char message[MAX_MSG_LEN];
    int count;
} ErrorStat;

#endif
