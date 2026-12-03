#define INPUT_LEN 30

#include <stdio.h>
#include "drinkman.h"

static const char *const CAN_PATH = "info/can_info.txt";
static const char *const READ = "r";

static Can state[CAN_COUNT];

static int is_valid_index(int var) {
    return var >= 0 && var < CAN_COUNT;
}

int init_drinkman(void) {
    FILE *fp = fopen(CAN_PATH, READ);
    if (fp == NULL) {
        return 1;
    }

    char input[INPUT_LEN];
    int loaded = 0;
    while (loaded < CAN_COUNT && fgets(input, sizeof input, fp) != NULL) {
        Can *can = &state[loaded];
        if (sscanf(input, "%4[^,], %d, %d", can->name, &can->price, &can->count) != 3) {
            continue;
        }
        loaded++;
    }

    if (fclose(fp) == EOF) {
        return 1;
    }

    return loaded == CAN_COUNT ? 0 : 1;
}

Can get_drink_state(int var) {
    if (!is_valid_index(var)) {
        Can empty = {"", 0, 0};
        return empty;
    }
    return state[var];
}

int add_drink(int var, int num) {
    if (!is_valid_index(var) || num <= 0) {
        return 1;
    }
    state[var].count += num;
    return 0;
}

int subtract_drink(int var, int num) {
    if (!is_valid_index(var) || state[var].count < 1) {
        return 1;
    }
    state[var].count -= num;
    return 0;
}

void print_state(void) {
    for (int i = 0; i < CAN_COUNT; i++) {
        const Can *can = &state[i];
        printf("name : %s, price : %d, count : %d\n", can->name, can->price, can->count);
    }
}
