#ifndef LOGMAN_H
#define LOGMAN_H

typedef enum {
    LOGMAN_INIT_SUCCEEDED,
    LOG_SUCCEEDED,
    LOG_OPEN_FAILED,
    LOG_PUT_FAILED,
    LOG_CLOSE_FAILED,
} LogResult;

LogResult logman_init(void);
LogResult write_log(const int count, ...);

//LogResult log_init_machine(void);
//LogResult log_print_state(void);
//LogResult log_print_log(void);

//LogResult log_input(const char *target, const char *number);
//LogResult log_output(const char *target, const char *number);

//LogResult log_logout(void);
//LogResult log_terminate(void);

#endif
