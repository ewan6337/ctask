#define INPUT_LEN 30

#include "calcman.h"
#include "logman.h"
#include <stdio.h>

static const char *const COIN_PATH = "info/coin_info.txt";
static const char *const READ = "r";

static Money state;

static int total(Money *m) {
  return m->p1k * 1000 + m->p500 * 500 + m->p100 * 100;
}

CalcResult init_calcman(void) {
  FILE *fp = fopen(COIN_PATH, READ);
  if (fp == NULL) {
    return COIN_OPEN_FAILED;
  }

  char input[INPUT_LEN];
  int *arr[3] = {&state.p1k, &state.p500, &state.p100};
  int loaded = 0;
  for (int i = 0; i < 3 && fgets(input, INPUT_LEN, fp) != NULL; i++) {
    int unit;
    if (sscanf(input, "%d, %d", &unit, arr[i]) != 2) {
      break;
    }
    loaded++;
  }

  if (fclose(fp) == EOF) {
    return COIN_CLOSE_FAILED;
  }

  if (loaded != 3) {
    return COIN_LOAD_FAILED;
  }

  return CALCMAN_INIT_SUCCEEDED;
}

CalcResult calc_extra(Money *input, Money *receive, Money *out) {
  int extra = total(input) - total(receive);
  if (extra < 0) {
    return NOT_ENOUGH_MONEY;
  }

  int have1k = state.p1k + input->p1k;
  int have500 = state.p500 + input->p500;
  int have100 = state.p100 + input->p100;

  Money value = {0, 0, 0};

  value.p1k = extra / 1000;
  if (value.p1k > have1k) {
    value.p1k = have1k;
  }
  extra -= value.p1k * 1000;

  value.p500 = extra / 500;
  if (value.p500 > have500) {
    value.p500 = have500;
  }
  extra -= value.p500 * 500;

  value.p100 = extra / 100;
  if (value.p100 > have100) {
    value.p100 = have100;
  }
  extra -= value.p100 * 100;

  if (extra != 0) {
    return NOT_ENOUGH_CHANGE;
  }

  push_money(input);
  pop_money(&value);

  *out = value;

  return CHANGE_SUCCEEDED;
}

CalcResult push_money(Money *input) {
  if (input->p1k < 0 || input->p500 < 0 || input->p100 < 0) {
    return COIN_INVALID_NUMBER;
  }

  state.p1k += input->p1k;
  state.p500 += input->p500;
  state.p100 += input->p100;

  log_input("coin", total(input));
  return COIN_INSERT_SUCCEEDED;
}

CalcResult pop_money(Money *input) {
  if (input->p1k < 0 || input->p500 < 0 || input->p100 < 0) {
    return COIN_INVALID_NUMBER;
  }
  if (state.p1k < input->p1k || state.p500 < input->p500 ||
      state.p100 < input->p100) {
    return NOT_ENOUGH_CHANGE;
  }

  state.p1k -= input->p1k;
  state.p500 -= input->p500;
  state.p100 -= input->p100;

  if (total(input) != 0) {
    log_output("coin", total(input));
  }
  return PAY_SUCCEEDED;
}

void print_money(void) {
  printf("1000 : %d\n", state.p1k);
  printf("500 : %d\n", state.p500);
  printf("100 : %d\n", state.p100);
  printf("total : %d\n", total(&state));
}
