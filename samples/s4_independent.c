// Independent submission: menu state machine and recursive GCD/LCM calculator
#include <stdio.h>

static long gcd_rec(long a, long b) {
    if (b == 0) {
        return (a < 0) ? -a : a;
    }
    return gcd_rec(b, a % b);
}

static void print_menu_action(int op, long x, long y) {
    switch (op) {
        case 1:
            printf("Sum: %ld\n", x + y);
            break;
        case 2:
            printf("Diff: %ld\n", x - y);
            break;
        case 3:
            printf("GCD: %ld\n", gcd_rec(x, y));
            break;
        case 4: {
            long g = gcd_rec(x, y);
            printf("LCM: %ld\n", (g == 0) ? 0 : (x / g) * y);
            break;
        }
        default:
            printf("Unknown op\n");
            break;
    }
}

int main(void) {
    int ops[4] = {1, 2, 3, 4};
    long a = 24, b = 36;
    int idx = 0;
    do {
        print_menu_action(ops[idx], a, b);
        idx++;
    } while (idx < 4);
    return 0;
}
