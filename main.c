#include "calcman.h"
#include "displayman.h"
#include "drinkman.h"
#include "logman.h"
#include <stdio.h>
#include <stdlib.h>

int is_end = 0;

int init_machine(void);
void user_session(void);
void admin_session(void);
void clear_input(void);
void wait_enter(void);

int main(void) {
  if (init_machine() != 0) {
    printf("machine init failed\n");
    return 1;
  }
  while (1) {
    char ID[30], PW[30];
    printf("ID:");
    if (scanf("%29s", ID) == EOF) {
      break;
    }
    printf("PW:");
    if (scanf("%29s", PW) == EOF) {
      break;
    }
    UserResult li = login(ID, PW);
    if (li == USER_LOGIN_SUCCEEDED) {
      user_session();
    } else if (li == ADMIN_LOGIN_SUCCEEDED) {
      admin_session();
    } else {
      printf("worng ID or PW\n");
      wait_enter();
#ifdef __linux__
      system("clear");
#else
      system("cls");
#endif
    }
    logout();
    if (is_end != 0) {
      break;
    }
  }
  log_terminate();
  return 0;
}

int init_machine(void) {
  if (init_drinkman() != DRINKMAN_INIT_SUCCEEDED) {
    return 1;
  }
  if (init_calcman() != CALCMAN_INIT_SUCCEEDED) {
    return 1;
  }
  log_init_machine();
  return 0;
}

void user_session(void) {
  while (1) {
    print_state();

    int select;
    printf("select drink (1~%d): ", CAN_COUNT);
    if (scanf("%d", &select) != 1) {
      clear_input();
      printf("invalid input\n");
      goto end;
    }
    const Can *can = get_can(select - 1);
    if (can == NULL) {
      printf("invalid input\n");
      goto end;
    }
    if (can->count <= 0) {
      printf("out of stock\n");
      goto end;
    }

    Money input = {0, 0, 0};
    printf("1000 count: ");
    if (scanf("%d", &input.p1k) != 1) {
      clear_input();
      printf("invalid input\n");
      goto end;
    }
    printf("500 count: ");
    if (scanf("%d", &input.p500) != 1) {
      clear_input();
      printf("invalid input\n");
      goto end;
    }
    printf("100 count: ");
    if (scanf("%d", &input.p100) != 1) {
      clear_input();
      printf("invalid input\n");
      goto end;
    }
    if (input.p1k < 0 || input.p500 < 0 || input.p100 < 0) {
      printf("invalid input\n");
      goto end;
    }

    Money price = {can->price / 1000, can->price % 1000 / 500,
                   can->price % 500 / 100};
    Money out = {0, 0, 0};
    CalcResult result = calc_extra(&input, &price, &out);

    if (result == CHANGE_SUCCEEDED) {
      subtract_drink(select - 1, 1);
      printf("%s is out\n", can->name);
      printf("change : 1000 x %d, 500 x %d, 100 x %d\n", out.p1k, out.p500,
             out.p100);
    } else if (result == NOT_ENOUGH_MONEY) {
      printf("not enough money\n");
    } else if (result == NOT_ENOUGH_CHANGE) {
      printf("not enough change in machine\n");
    }

  end:;
    int again = 0;
    while (again != 1 && again != 2) {
      printf("continue order? (1. yes  2. no): ");
      int read = scanf("%d", &again);
      if (read == EOF) {
        is_end = 1;
        return;
      }
      if (read != 1) {
        clear_input();
        again = 0;
      }
      if (again != 1 && again != 2) {
        printf("invalid input\n");
      }
    }
    if (again == 2) {
      return;
    }
  }
}

void admin_session(void) {
  while (1) {
    int input;
    printf("1. init machine    2. print state\n");
    printf("3. print log       4. log out\n");
    printf("5. machine terminate\n");
    int read = scanf("%d", &input);
    if (read == EOF) {
      is_end = 1;
      return;
    }
    if (read != 1) {
      clear_input();
      printf("invalid input\n");
      continue;
    }

    if (input == 1) {
      if (init_machine() != 0) {
        printf("machine init failed\n");
        is_end = 1;
        return;
      }
      printf("machine initialized\n");
    } else if (input == 2) {
      print_state();
      print_money();
    } else if (input == 3) {
      print_log();
    } else if (input == 4) {
      return;
    } else if (input == 5) {
      is_end = 1;
      return;
    } else {
      printf("invalid input\n");
    }
  }
}

void clear_input(void) {
  int c = getchar();
  while (c != '\n' && c != EOF) {
    c = getchar();
  }
}

void wait_enter(void) {
  printf("press enter to continue...");
  clear_input();
  clear_input();
}
