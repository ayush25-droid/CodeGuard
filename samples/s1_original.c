// Reference student submission: binary search and prefix sum check
#include <stdio.h>

int binary_search(const int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int count_above_threshold(const int arr[], int n, int limit) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] > limit) {
            count++;
        }
    }
    return count;
}

int main(void) {
    int nums[6] = {2, 5, 8, 12, 16, 23};
    int idx = binary_search(nums, 6, 12);
    int above = count_above_threshold(nums, 6, 10);
    printf("idx=%d above=%d\n", idx, above);
    return 0;
}
