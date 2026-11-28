#define TIME_LEN 20

#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include "logman.h"

static const char *const LOG_PATH = "../log/trace_log.txt";
static const char *const APPEND = "a";

static void get_time(char *str) {
    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);

    strftime(str, (size_t)TIME_LEN, "%Y-%m-%d %H:%M:%S", time_info);
}

static LogResult write_log(const int count, ...) {
    char ts[TIME_LEN];
    get_time(ts);

    FILE *fp = fopen(LOG_PATH, APPEND);
    if (fp == NULL) {
        return FILE_OPEN_FAILED;
    }

    va_list args;
    va_start(args, count);

    if (fprintf(fp, "%s", ts) < 0) {
        goto fail;
    }
    for (int i = 0; i < count; i++) {
        if (fprintf(fp, ", %s", va_arg(args, const char *)) < 0) {
            goto fail;
        }
    }
    if (fprintf(fp, "\n") < 0) {
        goto fail;
    }

    va_end(args);

    if (fclose(fp) == EOF) {
        return FILE_CLOSE_FAILED;
    }

    return SUCCESS;

fail:
    va_end(args);
    if (fclose(fp) == EOF) {
        return FILE_CLOSE_FAILED;
    }
    return FILE_PUT_FAILED;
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
