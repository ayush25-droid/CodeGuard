#ifndef DEQUE_H
#define DEQUE_H

#define DEQUE_CAP 4096

typedef struct {
    unsigned long long hash_val;
    int index;
} DequeItem;

typedef struct {
    DequeItem data[DEQUE_CAP];
    int front;
    int rear;
    int size;
    int capacity;
} MonotonicDeque;

void deque_init(MonotonicDeque *d, int cap);
void deque_clear(MonotonicDeque *d);
int deque_is_empty(const MonotonicDeque *d);
int deque_is_full(const MonotonicDeque *d);
int deque_push_back_monotonic(MonotonicDeque *d, unsigned long long val, int idx);
void deque_pop_front_expired(MonotonicDeque *d, int min_idx);
DequeItem deque_front(const MonotonicDeque *d);
int winnow_extract(const unsigned long long *hashes, int n, int w,
                   unsigned long long *out_fp, int *out_pos, int *out_count);

#endif
