#include <stdio.h>
#include "logman.h"

int main() {
    switch (log_login_attempt()) {
        case FILE_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case FILE_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case FILE_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }
    switch (log_init_machine()) {
        case FILE_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case FILE_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case FILE_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }
    switch (log_logout()) {
        case FILE_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case FILE_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case FILE_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }
    switch (log_print_log()) {
        case FILE_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case FILE_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case FILE_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }
    switch (log_print_state()) {
        case FILE_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case FILE_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case FILE_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }
    return 0;
}
