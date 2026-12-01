#include <stdio.h>
#include "logman.h"

int main(void) {
    switch (logman_init()) {
        case LOG_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case LOG_OPEN_FAILED:
            printf("file open failed\n");
            break;
        default:
            break;
    }

    switch (write_log(1, "login attempted")) {
        case LOG_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case LOG_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case LOG_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }

    switch (write_log(1, "admin logged in")) {
        case LOG_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case LOG_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case LOG_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }

    switch (write_log(1, "logged out\n\n")) {
        case LOG_CLOSE_FAILED:
            printf("file close failed\n");
            break;
        case LOG_OPEN_FAILED:
            printf("file open failed\n");
            break;
        case LOG_PUT_FAILED:
            printf("file put failed\n");
            break;
        default:
            break;
    }
    return 0;
}
