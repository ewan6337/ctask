#include <stdio.h>
#include "displayman.h"

int main(void) {
    switch (displayman_init()) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
        default:
            break;
    }

    switch (login("admi", "qwerty")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }
    switch (login("admine", "qwerty")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }
    switch (login("admin", "qwert")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }
    switch (login("admin", "qwertyu")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }
    switch (login("use", "123456")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }
    switch (login("usere", "123456")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }
    switch (login("user", "12345")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }
    switch (login("user", "1234567")) {
        case USER_OPEN_FAILED:
            printf("user open failed\n");
            break;
        case USER_CLOSE_FAILED:
            printf("user close failed\n");
            break;
        case LOGIN_FAILED:
            printf("login failed\n");
            break;
        case USER_LOGIN_SUCCEEDED:
            printf("user login succeeded\n");
            break;
        case ADMIN_LOGIN_SUCCEEDED:
            printf("admin login succeeded\n");
            break;
        default:
            break;
    }

    login("user", "123456");
    printf("%s\n", get_id());
    logout();
    printf("%s\n", get_id());
}
