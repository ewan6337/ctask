#include <stdio.h>
#include <string.h>
#include "drinkman.h"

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
    check("init_drinkman loads all cans", init_drinkman() == 0);

    const char *names[CAN_COUNT] = {"topA", "topB", "topC"};
    for (int i = 0; i < CAN_COUNT; i++) {
        Can can = get_drink_state(i);
        char label[64];
        snprintf(label, sizeof label, "can %d name is %s", i, names[i]);
        check(label, strcmp(can.name, names[i]) == 0);
        snprintf(label, sizeof label, "can %d price/count are valid", i);
        check(label, can.price > 0 && can.count >= 0);
    }

    Can before = get_drink_state(0);
    check("add_drink(0, 2) succeeds", add_drink(0, 2) == 0);
    check("count increased by 2", get_drink_state(0).count == before.count + 2);
    check("subtract_drink(0) succeeds", subtract_drink(0, 1) == 0);
    check("count decreased by 1", get_drink_state(0).count == before.count + 1);

    while (get_drink_state(1).count > 0) {
        subtract_drink(1, 1);
    }
    check("subtract_drink fails when empty", subtract_drink(1, 1) == 1);
    check("count stays 0 when empty", get_drink_state(1).count == 0);

    Can copy = get_drink_state(2);
    copy.count = 999;
    strcpy(copy.name, "XXXX");
    check("modifying returned copy keeps state", get_drink_state(2).count != 999
          && strcmp(get_drink_state(2).name, "topC") == 0);

    check("add_drink rejects 0", add_drink(0, 0) == 1);
    check("add_drink rejects negative", add_drink(0, -1) == 1);
    check("add_drink rejects bad index", add_drink(CAN_COUNT, 1) == 1);
    check("subtract_drink rejects bad index", subtract_drink(-1, 1) == 1);
    check("get_drink_state bad index returns empty", get_drink_state(-1).name[0] == '\0');

    printf("\n--- print_state ---\n");
    print_state();

    printf("\n%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
