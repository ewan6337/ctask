#ifndef DRINKMAN_H
#define DRINKMAN_H

#define CAN_COUNT 3
#define CAN_NAME_LEN 5

typedef struct {
    char name[CAN_NAME_LEN];
    int price;
    int count;
} Can;

int init_drinkman(void);
Can get_drink_state(int var);
int add_drink(int var, int num);
int subtract_drink(int var, int num);
void print_state(void);

#endif
