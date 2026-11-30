#define INPUT_LEN 30

#include <stdio.h>
#include <string.h>
#include "displayman.h"
#include "logman.h"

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
    FILE *fp = fopen(user_path, READ);
    if (fp == NULL) {
        return USER_OPEN_FAILED;
    }

    UserResult return_type;
    write_log(1, "login attempted");

    int is_admin = 0;
    if (strcmp(id, "admin") == 0) {
        is_admin = 1;
    }

    char input[INPUT_LEN], str_id[INPUT_LEN], str_pw[INPUT_LEN];
    int found = 0;
    while (fgets(input, INPUT_LEN, fp) != NULL) {
        if (sscanf(input, "%29s %29s", str_id, str_pw) != 2) {
            continue;
        }

        if (strcmp(id, str_id) == 0) {
            found = 1;
            break;
        }
    }

    if (found == 0) {
        write_log(3, "login failed", "wrong ID", id);
        return_type = LOGIN_FAILED;
        goto end;
    }

    if (strcmp(pw, str_pw) != 0) {
        write_log(2, "login failed", "wrong PW");
        return_type = LOGIN_FAILED;
        goto end;
    }

    if (fclose(fp) == EOF) {
        return USER_CLOSE_FAILED;
    }

    if (is_admin == 1) {
        write_log(1, "admin logged in");
        return ADMIN_LOGIN_SUCCEEDED;
    } else {
        write_log(2, "login succeeded", id);
        return USER_LOGIN_SUCCEEDED;
    }

    end:
    if (fclose(fp) == EOF) {
        return USER_CLOSE_FAILED;
    }
    return return_type;
}
