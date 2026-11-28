#ifndef LOGMAN_H
#define LOGMAN_H

typedef enum {
    SUCCESS,
    FILE_OPEN_FAILED,
    FILE_CLOSE_FAILED,
    FILE_PUT_FAILED,
} LogResult;

LogResult log_login_attempt(void);
LogResult log_login_failure(const char *reason);
LogResult log_login_success(const char *user_id);
LogResult log_admin_login(const char *admin_id);

LogResult log_init_machine(void);
LogResult log_print_state(void);
LogResult log_print_log(void);

LogResult log_input(const char *target, const char *number);
LogResult log_output(const char *target, const char *number);

LogResult log_logout(void);
LogResult log_terminate(void);

#endif
