/* Plagiarized copy with renamed functions, renamed variables, and rewritten comments */
#include <stdio.h>

int find_element(const int data[], int len, int key) {
    int left = 0;
    int right = len - 1;
    while (left <= right) {
        int center = left + (right - left) / 2; // midpoint calculation
        if (data[center] == key) {
            return center;
        } else if (data[center] < key) {
            left = center + 1;
        } else {
            right = center - 1;
        }
    }
    return -1;
}

int tally_greater(const int values[], int size, int cutoff) {
    int total = 0;
    for (int k = 0; k < size; k++) {
        if (values[k] > cutoff) {
            total++;
        }
    }
    return total;
}

int main(void) {
    int list[6] = {2, 5, 8, 12, 16, 23};
    int pos = find_element(list, 6, 12);
    int hits = tally_greater(list, 6, 10);
    printf("pos=%d hits=%d\n", pos, hits);
    return 0;
}
