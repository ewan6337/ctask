#include <stdio.h>
#include <string.h>
#include "displayman.h"

static int failures = 0;

static const char *result_name(UserResult result) {
    switch (result) {
        case DISPLAYMAN_INIT_SUCCEEDED: return "DISPLAYMAN_INIT_SUCCEEDED";
        case ADMIN_LOGIN_SUCCEEDED: return "ADMIN_LOGIN_SUCCEEDED";
        case USER_LOGIN_SUCCEEDED: return "USER_LOGIN_SUCCEEDED";
        case LOGIN_FAILED: return "LOGIN_FAILED";
        case LOGOUT_SUCCEEDED: return "LOGOUT_SUCCEEDED";
        case USER_OPEN_FAILED: return "USER_OPEN_FAILED";
        case USER_CLOSE_FAILED: return "USER_CLOSE_FAILED";
        default: return "UNKNOWN";
    }
}

static void check_login(const char *id, const char *pw, UserResult expected) {
    UserResult got = login(id, pw);
    if (got == expected) {
        printf("[ OK ] login(\"%s\", \"%s\") -> %s\n", id, pw, result_name(got));
    } else {
        printf("[FAIL] login(\"%s\", \"%s\") -> %s (expected %s)\n",
               id, pw, result_name(got), result_name(expected));
        failures++;
    }
    logout();
}

static void check(const char *name, int condition) {
    if (condition) {
        printf("[ OK ] %s\n", name);
    } else {
        printf("[FAIL] %s\n", name);
        failures++;
    }
}

static const char *show(const char *s) {
    return s == NULL ? "(NULL)" : s;
}

int main(void) {
    check_login("admi", "qwerty", LOGIN_FAILED);
    check_login("admine", "qwerty", LOGIN_FAILED);
    check_login("admin", "qwert", LOGIN_FAILED);
    check_login("admin", "qwertyu", LOGIN_FAILED);
    check_login("use", "123456", LOGIN_FAILED);
    check_login("usere", "123456", LOGIN_FAILED);
    check_login("user", "12345", LOGIN_FAILED);
    check_login("user", "1234567", LOGIN_FAILED);
    check_login("", "", LOGIN_FAILED);

    check_login("admin", "qwerty", ADMIN_LOGIN_SUCCEEDED);
    check_login("user", "123456", USER_LOGIN_SUCCEEDED);

    check("get_id is NULL before login", get_id() == NULL);

    login("user", "123456");
    const char *id = get_id();
    printf("       get_id after login: %s\n", show(id));
    check("get_id returns \"user\" after login", id != NULL && strcmp(id, "user") == 0);

    check("logout succeeds when logged in", logout() == 0);
    printf("       get_id after logout: %s\n", show(get_id()));
    check("get_id is NULL after logout", get_id() == NULL);
    check("logout fails when not logged in", logout() == 1);

    login("user", "wrong");
    printf("       get_id after failed login: %s\n", show(get_id()));
    check("get_id is NULL after failed login", get_id() == NULL);

    printf("\n%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
