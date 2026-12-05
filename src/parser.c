#include <stdio.h>
#include <string.h>
#include "parser.h"

int load_logs(const char *filename, LogEntry logs[], int max_size, int *skipped)
{
    FILE *f = fopen(filename, "r");
    if (!f)
        return -1;

    char line[512];
    int count = 0;
    *skipped = 0;

    while (fgets(line, sizeof(line), f))
    {
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0)
            continue;

        LogEntry entry;
        if (sscanf(line, "%d:%d:%d %15s %d %127[^\n]",
                   &entry.hour, &entry.minute, &entry.second,
                   entry.level, &entry.code, entry.message) == 6)
        {
            if (entry.hour >= 0 && entry.hour < 24 &&
                entry.minute >= 0 && entry.minute < 60 &&
                entry.second >= 0 && entry.second < 60)
            {
                if (count < max_size)
                    logs[count++] = entry;
            }
            else
            {
                (*skipped)++;
            }
        }
        else
        {
            (*skipped)++;
        }
    }
    fclose(f);
    return count;
}
