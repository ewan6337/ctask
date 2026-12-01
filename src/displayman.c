#define INPUT_LEN 30

#include <stdio.h>
#include <string.h>
#include "displayman.h"
#include "logman.h"

static char user_id[INPUT_LEN];
static char user_pw[INPUT_LEN];

static const char *user_path = "info/user_info.txt";
static const char *const SUB_USER_PATH = "../info/user_info.txt";
static const char *const READ = "r";

UserResult displayman_init(void) {
    FILE *fp = fopen(user_path, READ);
    if (fp != NULL) {
        if (fclose(fp) == EOF) {
            return USER_CLOSE_FAILED;
        }
        return DISPLAYMAN_INIT_SUCCEEDED;
    }

    fp = fopen(SUB_USER_PATH, READ);
    if (fp == NULL) {
        return USER_OPEN_FAILED;
    }

    user_path = SUB_USER_PATH;

    if (fclose(fp) == EOF) {
        return USER_CLOSE_FAILED;
    }

    return DISPLAYMAN_INIT_SUCCEEDED;
}

UserResult login(const char *id, const char *pw) {
    write_log(1, "login attempted");
    int is_admin = strcmp(id, "admin") == 0 ? 1 : 0;

    FILE *fp = fopen(user_path, READ);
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
        write_log(2, "login failed", "wrong ID");
        return LOGIN_FAILED;
    }

    if (strcmp(pw, user_pw) != 0) {
        write_log(2, "login failed", "wrong PW");
        logout();
        return LOGIN_FAILED;
    }

    if (is_admin == 1) {
        write_log(1, "admin logged in");
        return ADMIN_LOGIN_SUCCEEDED;
    } else {
        write_log(2, "login succeeded", id);
        return USER_LOGIN_SUCCEEDED;
    }
}

const char *get_id() {
    return user_id;
}

void logout() {
    write_log(1, "logged out\n\n");
    user_id[0] = '\0';
    user_pw[0] = '\0';
}
