#include "calcman.h"
#include <stdio.h>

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
  check("init_calcman loads coins", init_calcman() == CALCMAN_INIT_SUCCEEDED);

  printf("\n--- print_money (init) ---\n");
  print_money();
  printf("\n");

  Money add = {1, 1, 1};
  check("push_money {1, 1, 1} succeeds",
        push_money(&add) == COIN_INSERT_SUCCEEDED);
  check("pop_money {1, 1, 1} succeeds", pop_money(&add) == PAY_SUCCEEDED);

  Money negative = {0, -1, 0};
  check("push_money rejects negative",
        push_money(&negative) == COIN_INVALID_NUMBER);
  check("pop_money rejects negative",
        pop_money(&negative) == COIN_INVALID_NUMBER);

  Money too_many = {100, 0, 0};
  check("pop_money more than stock fails",
        pop_money(&too_many) == NOT_ENOUGH_CHANGE);

  // 2000 - 1700 = 300 -> 100 x 3
  Money input = {2, 0, 0};
  Money price = {1, 1, 2};
  Money out = {0, 0, 0};
  check("calc_extra 2000 - 1700 succeeds",
        calc_extra(&input, &price, &out) == CHANGE_SUCCEEDED);
  check("change is 100 x 3", out.p1k == 0 && out.p500 == 0 && out.p100 == 3);

  // 1500 - 1500 = 0
  Money exact = {1, 1, 0};
  Money exact_price = {1, 1, 0};
  check("calc_extra exact money succeeds",
        calc_extra(&exact, &exact_price, &out) == CHANGE_SUCCEEDED);
  check("change is 0", out.p1k == 0 && out.p500 == 0 && out.p100 == 0);

  // 1000 < 1700
  Money small = {1, 0, 0};
  check("calc_extra not enough money fails",
        calc_extra(&small, &price, &out) == NOT_ENOUGH_MONEY);

  // 100원을 모두 꺼낸 뒤 100원 거스름돈이 필요한 경우
  Money all100 = {0, 0, 2};
  check("pop_money all 100 succeeds", pop_money(&all100) == PAY_SUCCEEDED);
  Money input2 = {2, 0, 0};
  Money price2 = {1, 0, 9}; // 1900 -> 100 change needed
  check("calc_extra not enough change fails",
        calc_extra(&input2, &price2, &out) == NOT_ENOUGH_CHANGE);

  printf("\n--- print_money ---\n");
  print_money();

  printf("\n%d failure(s)\n", failures);
  return failures == 0 ? 0 : 1;
}
