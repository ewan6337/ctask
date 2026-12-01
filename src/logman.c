#define TIME_LEN 20

#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include "logman.h"

static const char *log_path = "log/trace_log.txt";
static const char *const SUB_LOG_PATH = "../log/trace_log.txt";
static const char *const APPEND = "a";

static void get_time(char *str) {
    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);

    strftime(str, (size_t)TIME_LEN, "%Y-%m-%d %H:%M:%S", time_info);
}

LogResult logman_init(void) {
    FILE *fp = fopen(log_path, APPEND);
    if (fp != NULL) {
        if (fclose(fp) == EOF) {
            return LOG_CLOSE_FAILED;
        }
        return LOGMAN_INIT_SUCCEEDED;
    }

    fp = fopen(SUB_LOG_PATH, APPEND);
    if (fp == NULL) {
        return LOG_OPEN_FAILED;
    }

    log_path = SUB_LOG_PATH;

    if (fclose(fp) == EOF) {
        return LOG_CLOSE_FAILED;
    }

    return LOGMAN_INIT_SUCCEEDED;
}

LogResult write_log(const int count, ...) {
    FILE *fp = fopen(log_path, APPEND);
    if (fp == NULL) {
        return LOG_OPEN_FAILED;
    }

    char ts[TIME_LEN];
    get_time(ts);
    fprintf(fp, "%s", ts);

    va_list args;
    va_start(args, count);
    for (int i = 0; i < count; i++) {
        fprintf(fp, ", %s", va_arg(args, const char *));
    }
    va_end(args);

    fputc('\n', fp);

    int write_failed = ferror(fp);

    if (fclose(fp) == EOF) {
        return LOG_CLOSE_FAILED;
    }

    return write_failed == 0 ? LOG_SUCCEEDED : LOG_PUT_FAILED;
}
