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

static FILE *open_log(void) {
    FILE *fp = fopen(log_path, APPEND);
    if (fp != NULL) {
        return fp;
    }

    fp = fopen(SUB_LOG_PATH, APPEND);
    if (fp == NULL) {
        return NULL;
    }

    log_path = SUB_LOG_PATH;
    char ts[TIME_LEN];
    get_time(ts);
    fprintf(fp, "%s, log_path was changed to SUB_LOG_PATH\n", ts);
    return fp;
}

static LogResult write_log(const int count, ...) {
    FILE *fp = open_log();
    if (fp == NULL) {
        return FILE_OPEN_FAILED;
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

    if (fclose(fp) == EOF) {
        return FILE_CLOSE_FAILED;
    }

    if (ferror(fp) == 0) {
        return SUCCESS;
    } else {
        return FILE_CLOSE_FAILED;
    }
}

LogResult log_login_attempt(void) {
    return write_log(1, "login attempted");
}

LogResult log_login_failure(const char *reason) {
    return write_log(2, "login failed", reason);
}

LogResult log_login_success(const char *user_id) {
    return write_log(2, "login succeeded", user_id);
}

LogResult log_admin_login(const char *admin_id) {
    return write_log(2, "admin logged in", admin_id);
}

LogResult log_init_machine(void) {
    return write_log(1, "machine initialized");
}

LogResult log_print_state(void) {
    return write_log(1, "state printed");
}

LogResult log_print_log(void) {
    return write_log(1, "log printed");
}

LogResult log_input(const char *target, const char *number) {
    return write_log(3, "input", target, number);
}

LogResult log_output(const char *target, const char *number) {
    return write_log(3, "output", target, number);
}

LogResult log_logout(void) {
    return write_log(1, "logged out\n\n");
}

LogResult log_terminate(void) {
    return write_log(1, "process terminated\n\n");
}
