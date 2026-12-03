#ifndef DRINKMAN_H
#define DRINKMAN_H

#define CAN_COUNT 3
#define CAN_NAME_LEN 5

typedef struct {
  char name[CAN_NAME_LEN];
  int price;
  int count;
} Can;

typedef enum {
  DRINKMAN_INIT_SUCCEEDED,
  DRINK_ADD_SUCCEEDED,
  DRINK_SUBTRACT_SUCCEEDED,
  DRINK_INVALID_INDEX,
  DRINK_INVALID_NUMBER,
  DRINK_OUT_OF_STOCK,
  CAN_OPEN_FAILED,
  CAN_LOAD_FAILED,
  CAN_CLOSE_FAILED,
} DrinkResult;

DrinkResult init_drinkman(void);

const Can *get_can(int var);

DrinkResult add_drink(int var, int num);
DrinkResult subtract_drink(int var, int num);
void print_state(void);

#endif
