#include <stdio.h>
#include "logman.h"

static int failures = 0;

static void check(const char *name, LogResult result) {
    switch (result) {
        case LOG_SUCCEEDED:
            printf("[ OK ] %s\n", name);
            return;
        case LOG_OPEN_FAILED:
            printf("[FAIL] %s: file open failed\n", name);
            break;
        case LOG_PUT_FAILED:
            printf("[FAIL] %s: file put failed\n", name);
            break;
        case LOG_CLOSE_FAILED:
            printf("[FAIL] %s: file close failed\n", name);
            break;
        default:
            printf("[FAIL] %s: unexpected result %d\n", name, (int)result);
            break;
    }
    failures++;
}

int main(void) {
    check("log_init_machine", log_init_machine());

    check("log_login_attempt", log_login_attempt());
    check("log_login_failure", log_login_failure("wrong PW"));
    check("log_login_success", log_login_success("user01"));
    check("log_admin_login", log_admin_login());

    check("log_print_state", log_print_state());
    check("log_print_log", log_print_log());

    check("log_input", log_input("coin", "500"));
    check("log_output", log_output("cola", "1"));

    check("log_logout", log_logout());
    check("log_terminate", log_terminate());

    printf("\n%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
