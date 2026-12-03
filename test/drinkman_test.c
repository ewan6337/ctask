#include "drinkman.h"
#include <stdio.h>
#include <string.h>

static int failures = 0;

static void check(const char *name, int condition) {
  if (condition) {
    printf("[ OK ] %s\n", name);
  } else {
    printf("[FAIL] %s\n", name);
    failures++;
  }
}

int main(void) {
  check("init_drinkman loads all cans",
        init_drinkman() == DRINKMAN_INIT_SUCCEEDED);

  const char *names[CAN_COUNT] = {"topA", "topB", "topC"};
  for (int i = 0; i < CAN_COUNT; i++) {
    const Can *can = get_can(i);
    char label[64];
    snprintf(label, sizeof label, "can %d name is %s", i, names[i]);
    check(label, can != NULL && strcmp(can->name, names[i]) == 0);
    snprintf(label, sizeof label, "can %d price/count are valid", i);
    check(label, can != NULL && can->price > 0 && can->count >= 0);
  }

  int before = get_can(0)->count;
  check("add_drink(0, 2) succeeds", add_drink(0, 2) == DRINK_ADD_SUCCEEDED);
  check("count increased by 2", get_can(0)->count == before + 2);
  check("subtract_drink(0, 1) succeeds",
        subtract_drink(0, 1) == DRINK_SUBTRACT_SUCCEEDED);
  check("count decreased by 1", get_can(0)->count == before + 1);

  int stock = get_can(1)->count;
  check("subtract_drink more than stock fails",
        subtract_drink(1, stock + 1) == DRINK_OUT_OF_STOCK);
  check("count unchanged after over-subtract", get_can(1)->count == stock);

  while (get_can(1)->count > 0) {
    subtract_drink(1, 1);
  }
  check("subtract_drink fails when empty",
        subtract_drink(1, 1) == DRINK_OUT_OF_STOCK);
  check("count stays 0 when empty", get_can(1)->count == 0);

  check("add_drink rejects 0", add_drink(0, 0) == DRINK_INVALID_NUMBER);
  check("add_drink rejects negative", add_drink(0, -1) == DRINK_INVALID_NUMBER);
  check("subtract_drink rejects 0",
        subtract_drink(0, 0) == DRINK_INVALID_NUMBER);
  check("subtract_drink rejects negative",
        subtract_drink(0, -1) == DRINK_INVALID_NUMBER);
  check("add_drink rejects bad index",
        add_drink(CAN_COUNT, 1) == DRINK_INVALID_INDEX);
  check("subtract_drink rejects bad index",
        subtract_drink(-1, 1) == DRINK_INVALID_INDEX);
  check("get_can bad index returns NULL",
        get_can(-1) == NULL && get_can(CAN_COUNT) == NULL);

  printf("\n--- print_state ---\n");
  print_state();

  printf("\n%d failure(s)\n", failures);
  return failures == 0 ? 0 : 1;
}
