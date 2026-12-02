#include "deque.h"
#include <stddef.h>

void deque_init(MonotonicDeque *d, int cap) {
    if (d == NULL) {
        return;
    }
    if (cap <= 0) {
        cap = 1;
    } else if (cap > DEQUE_CAP) {
        cap = DEQUE_CAP;
    }
    d->front = 0;
    d->rear = -1;
    d->size = 0;
    d->capacity = cap;
}

void deque_clear(MonotonicDeque *d) {
    if (d == NULL) {
        return;
    }
    d->front = 0;
    d->rear = -1;
    d->size = 0;
}

int deque_is_empty(const MonotonicDeque *d) {
    return (d == NULL || d->size == 0);
}

int deque_is_full(const MonotonicDeque *d) {
    return (d != NULL && d->size >= d->capacity);
}

int deque_push_back_monotonic(MonotonicDeque *d, unsigned long long val, int idx) {
    if (d == NULL || d->capacity <= 0) {
        return 0;
    }

    /* Pop elements >= val from rear to keep hashes non-decreasing;
     * using >= makes ties pick the rightmost minimum in Winnowing. */
    while (!deque_is_empty(d) && d->data[d->rear].hash_val >= val) {
        d->rear = (d->rear - 1 + d->capacity) % d->capacity;
        d->size--;
    }

    if (deque_is_full(d)) {
        return 0;
    }

    d->rear = (d->rear + 1) % d->capacity;
    d->data[d->rear].hash_val = val;
    d->data[d->rear].index = idx;
    d->size++;
    return 1;
}

void deque_pop_front_expired(MonotonicDeque *d, int min_idx) {
    if (d == NULL || d->capacity <= 0) {
        return;
    }
    while (!deque_is_empty(d) && d->data[d->front].index < min_idx) {
        d->front = (d->front + 1) % d->capacity;
        d->size--;
    }
}

DequeItem deque_front(const MonotonicDeque *d) {
    DequeItem empty_item = {0ULL, -1};
    if (deque_is_empty(d)) {
        return empty_item;
    }
    return d->data[d->front];
}

int winnow_extract(const unsigned long long *hashes, int n, int w,
                   unsigned long long *out_fp, int *out_pos, int *out_count) {
    if (hashes == NULL || out_fp == NULL || out_pos == NULL || out_count == NULL) {
        return -1;
    }
    *out_count = 0;

    if (n <= 0 || w <= 0 || w > n || w > DEQUE_CAP) {
        return -1;
    }

    MonotonicDeque d;
    deque_init(&d, w);

    int last_selected_idx = -1;
    for (int i = 0; i < n; i++) {
        deque_pop_front_expired(&d, i - w + 1);
        if (!deque_push_back_monotonic(&d, hashes[i], i)) {
            return -1;
        }
        if (i >= w - 1) {
            DequeItem min_item = deque_front(&d);
            if (min_item.index != last_selected_idx) {
                out_fp[*out_count] = min_item.hash_val;
                out_pos[*out_count] = min_item.index;
                (*out_count)++;
                last_selected_idx = min_item.index;
            }
        }
    }
    return 0;
}
