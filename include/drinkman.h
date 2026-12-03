#ifndef DRINKMAN_H
#define DRINKMAN_H

typedef struct {
    char name[5];
    int price;
    int count;
} Can;

int init_drinkman(void);
Can get_drink_state(int var);
void add_drink(int var, int num);
int subtract_drink(int var);
void print_state(void);

#endif
