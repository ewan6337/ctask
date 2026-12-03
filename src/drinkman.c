#define INPUT_LEN 30
#define CAN_COUNT 3

#include <stdio.h>
#include "drinkman.h"

static const char *const CAN_PATH = "info/can_info.txt";
static const char *const READ = "r";

static Can state[CAN_COUNT];

int init_drinkman(void) {
    FILE *fp = fopen(CAN_PATH, READ);
    if (fp == NULL) {
        return 1;
    }

    char input[INPUT_LEN];
    Can can;
    for (int i = 0; i < CAN_COUNT && fgets(input, INPUT_LEN, fp) != NULL; i++) {
        can = state[i];
    if (sscanf(input, "%5[^,], %d, %d", can.name, &can.price, &can.count) != CAN_COUNT) {
            continue;
        }
    }

    if (fclose(fp) == EOF) {
        return 1;
    }

    return 0;
}

Can get_drink_state(int var) {
    return state[var];
}

void add_drink(int var, int num) {
    state[var].count += num;
    return;
}

int subtract_drink(int var) {
    Can can = state[var];
    if (can.count < 1) {
        return 1;
    }
    can.count--;
    return 0;
}

void print_state(void) {
    Can can;
    for (int i = 0; i < CAN_COUNT; i++) {
        can = state[i];
        printf("name : %s, price : %d, count : %d", can.name, can.price, can.count);
    }
}
