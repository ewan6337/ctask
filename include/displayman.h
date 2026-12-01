#ifndef DISPLAYMAN_H
#define DISPLAYMAN_H

typedef enum {
    DISPLAYMAN_INIT_SUCCEEDED,
    ADMIN_LOGIN_SUCCEEDED,
    USER_LOGIN_SUCCEEDED,
    LOGIN_FAILED,
    LOGOUT_SUCCEEDED,
    USER_OPEN_FAILED,
    USER_CLOSE_FAILED,
} UserResult;

UserResult displayman_init(void);

UserResult login(const char *id, const char *pw);

const char *get_id();

void logout();

#endif
