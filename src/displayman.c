#define INPUT_LEN 30

#include <stdio.h>
#include <string.h>
#include "displayman.h"
#include "logman.h"

static const char *const USER_PATH = "info/user_info.txt";
static const char *const READ = "r";

static char user_id[INPUT_LEN];
static char user_pw[INPUT_LEN];
static int is_logged_in = 0;

UserResult login(const char *id, const char *pw) {
    log_login_attempt();
    int is_admin = strcmp(id, "admin") == 0 ? 1 : 0;

    FILE *fp = fopen(USER_PATH, READ);
    if (fp == NULL) {
        return USER_OPEN_FAILED;
    }

    char input[INPUT_LEN];
    int found = 0;
    while (fgets(input, INPUT_LEN, fp) != NULL) {
        if (sscanf(input, "%29[^,], %29s", user_id, user_pw) != 2) {
            continue;
        }

        if (strcmp(id, user_id) == 0) {
            found = 1;
            break;
        }
    }

    if (fclose(fp) == EOF) {
        return USER_CLOSE_FAILED;
    }

    if (found == 0) {
        log_login_failure("wrong ID");
        return LOGIN_FAILED;
    }

    if (strcmp(pw, user_pw) != 0) {
        log_login_failure("wrong PW");
        logout();
        return LOGIN_FAILED;
    }

    if (is_admin == 1) {
        log_admin_login();
        is_logged_in = 2;
        return ADMIN_LOGIN_SUCCEEDED;
    } else {
        log_login_success(id);
        is_logged_in = 1;
        return USER_LOGIN_SUCCEEDED;
    }
}

const char *get_id() {
    if (is_logged_in == 0) {
        return NULL;
    }
    return user_id;
}

int logout() {
    if (is_logged_in == 0) {
        return 1;
    }
    log_logout();
    is_logged_in = 0;
    user_id[0] = '\0';
    user_pw[0] = '\0';
    return 0;
}
