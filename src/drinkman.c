#define INPUT_LEN 30

#include "drinkman.h"
#include "logman.h"
#include <stdio.h>

static const char *const CAN_PATH = "info/can_info.txt";
static const char *const READ = "r";

static Can state[CAN_COUNT];

static int is_valid_index(int var) { return var >= 0 && var < CAN_COUNT; }

DrinkResult init_drinkman(void) {
  FILE *fp = fopen(CAN_PATH, READ);
  if (fp == NULL) {
    return CAN_OPEN_FAILED;
  }

  char input[INPUT_LEN];
  int i = 0;
  while (i < CAN_COUNT && fgets(input, INPUT_LEN, fp) != NULL) {
    Can *can = &state[i];
    if (sscanf(input, "%4[^,], %d, %d", can->name, &can->price, &can->count) !=
        3) {
      continue;
    }
    i++;
  }

  if (fclose(fp) == EOF) {
    return CAN_CLOSE_FAILED;
  }

  return DRINKMAN_INIT_SUCCEEDED;
}

const Can *get_can(int var) {
  if (!is_valid_index(var)) {
    return NULL;
  }
  return &state[var];
}

DrinkResult add_drink(int var, int num) {
  if (!is_valid_index(var)) {
    return DRINK_INVALID_INDEX;
  }
  if (num <= 0) {
    return DRINK_INVALID_NUMBER;
  }

  state[var].count += num;

  log_input(state[var].name, num);
  return DRINK_ADD_SUCCEEDED;
}

DrinkResult subtract_drink(int var, int num) {
  if (!is_valid_index(var)) {
    return DRINK_INVALID_INDEX;
  }
  if (num <= 0) {
    return DRINK_INVALID_NUMBER;
  }
  if (state[var].count < num) {
    return DRINK_OUT_OF_STOCK;
  }

  state[var].count -= num;

  log_output(state[var].name, num);
  return DRINK_SUBTRACT_SUCCEEDED;
}

void print_state(void) {
  log_print_state();
  int total = 0;
  for (int i = 0; i < CAN_COUNT; i++) {
    const Can *can = &state[i];
    total += can->count * can->price;
    printf("name : %s, price : %d, count : %d\n", can->name, can->price,
           can->count);
  }
  printf("total : %d\n", total);
}
