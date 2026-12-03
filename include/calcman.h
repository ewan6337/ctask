#ifndef CALCMAN_H
#define CALCMAN_H

typedef enum {
  CALCMAN_INIT_SUCCEEDED,
  COIN_INSERT_SUCCEEDED,
  PAY_SUCCEEDED,
  CHANGE_SUCCEEDED,
  COIN_INVALID_UNIT,
  COIN_INVALID_NUMBER,
  NOT_ENOUGH_MONEY,
  NOT_ENOUGH_CHANGE,
  COIN_OPEN_FAILED,
  COIN_LOAD_FAILED,
  COIN_CLOSE_FAILED,
} CalcResult;

typedef struct {
    int p1k;
    int p500;
    int p100;
} Money;

CalcResult init_calcman(void);

CalcResult clac_extra(Money *input, Money *receive, Money *out);

CalcResult push_money(Money *input);
CalcResult pop_money(Money *input);
void print_money(void);

#endif
