#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/deque.h"
#include "../src/hashtable.h"
#include "../src/normalizer.h"
#include "../src/similarity.h"

static void brute_force_winnow(const unsigned long long *hashes, int n, int w,
                               unsigned long long *out_fp, int *out_pos, int *out_count) {
    *out_count = 0;
    int last_idx = -1;

    for (int i = w - 1; i < n; i++) {
        int start = i - w + 1;
        unsigned long long min_val = hashes[start];
        int min_idx = start;

        for (int j = start + 1; j <= i; j++) {
            if (hashes[j] <= min_val) {
                min_val = hashes[j];
                min_idx = j;
            }
        }
        if (min_idx != last_idx) {
            out_fp[*out_count] = min_val;
            out_pos[*out_count] = min_idx;
            (*out_count)++;
            last_idx = min_idx;
        }
    }
}

static void verify_against_brute_force(const unsigned long long *hashes, int n, int w) {
    unsigned long long got_fp[512];
    int got_pos[512];
    int got_count = -1;

    unsigned long long exp_fp[512];
    int exp_pos[512];
    int exp_count = -1;

    int rc = winnow_extract(hashes, n, w, got_fp, got_pos, &got_count);
    assert(rc == 0);

    brute_force_winnow(hashes, n, w, exp_fp, exp_pos, &exp_count);
    assert(got_count == exp_count);

    for (int i = 0; i < got_count; i++) {
        assert(got_fp[i] == exp_fp[i]);
        assert(got_pos[i] == exp_pos[i]);
    }

    /* Also check step-by-step window minimum at every window position. */
    MonotonicDeque d;
    deque_init(&d, w);
    for (int i = 0; i < n; i++) {
        deque_pop_front_expired(&d, i - w + 1);
        assert(deque_push_back_monotonic(&d, hashes[i], i) == 1);
        if (i >= w - 1) {
            int start = i - w + 1;
            unsigned long long min_val = hashes[start];
            int min_idx = start;
            for (int j = start + 1; j <= i; j++) {
                if (hashes[j] <= min_val) {
                    min_val = hashes[j];
                    min_idx = j;
                }
            }
            DequeItem f = deque_front(&d);
            assert(f.hash_val == min_val);
            assert(f.index == min_idx);
        }
    }
}

static void test_empty_and_full(void) {
    MonotonicDeque d;
    deque_init(&d, 3);
    assert(deque_is_empty(&d) == 1);
    assert(deque_is_full(&d) == 0);
    assert(deque_front(&d).index == -1);

    deque_pop_front_expired(&d, 5);
    assert(deque_is_empty(&d) == 1);

    /* Increasing sequence fills capacity without popping from rear. */
    assert(deque_push_back_monotonic(&d, 10ULL, 0) == 1);
    assert(deque_push_back_monotonic(&d, 20ULL, 1) == 1);
    assert(deque_push_back_monotonic(&d, 30ULL, 2) == 1);
    assert(deque_is_full(&d) == 1);

    /* Pushing a larger element while full must fail safely. */
    assert(deque_push_back_monotonic(&d, 40ULL, 3) == 0);
    assert(d.size == 3);
    assert(deque_front(&d).hash_val == 10ULL);

    /* Pushing a smaller element pops dominated items and succeeds. */
    assert(deque_push_back_monotonic(&d, 5ULL, 4) == 1);
    assert(d.size == 1);
    assert(deque_front(&d).hash_val == 5ULL);
    assert(deque_front(&d).index == 4);

    deque_clear(&d);
    assert(deque_is_empty(&d) == 1);
    assert(deque_is_full(&d) == 0);
}

static void test_edge_cases(void) {
    unsigned long long dummy[8] = {9, 3, 5, 3, 7, 1, 8, 2};
    unsigned long long fp[16];
    int pos[16];
    int count = 99;

    /* Empty / invalid inputs */
    assert(winnow_extract(dummy, 0, 3, fp, pos, &count) == -1 && count == 0);
    assert(winnow_extract(NULL, 5, 3, fp, pos, &count) == -1);
    assert(winnow_extract(dummy, 8, 0, fp, pos, &count) == -1 && count == 0);
    assert(winnow_extract(dummy, 8, -2, fp, pos, &count) == -1 && count == 0);

    /* w > n and w > DEQUE_CAP */
    assert(winnow_extract(dummy, 8, 9, fp, pos, &count) == -1 && count == 0);
    assert(winnow_extract(dummy, 8, DEQUE_CAP + 1, fp, pos, &count) == -1 && count == 0);

    /* w = 1: every hash becomes a fingerprint */
    assert(winnow_extract(dummy, 8, 1, fp, pos, &count) == 0);
    assert(count == 8);
    for (int i = 0; i < 8; i++) {
        assert(fp[i] == dummy[i]);
        assert(pos[i] == i);
    }

    /* w = n with tie: picks rightmost global minimum */
    unsigned long long tied[5] = {9, 3, 5, 3, 7};
    assert(winnow_extract(tied, 5, 5, fp, pos, &count) == 0);
    assert(count == 1);
    assert(fp[0] == 3ULL && pos[0] == 3);

    /* Structured sequences */
    unsigned long long equal_arr[20];
    unsigned long long asc_arr[20];
    unsigned long long desc_arr[20];
    for (int i = 0; i < 20; i++) {
        equal_arr[i] = 42ULL;
        asc_arr[i] = (unsigned long long)(i + 1);
        desc_arr[i] = (unsigned long long)(100 - i);
    }
    verify_against_brute_force(equal_arr, 20, 4);
    verify_against_brute_force(asc_arr, 20, 5);
    verify_against_brute_force(desc_arr, 20, 5);
}

static void test_random_arrays(void) {
    unsigned long long hashes[512];
    srand(12345U);

    for (int trial = 0; trial < 50; trial++) {
        int n = 1 + (rand() % 300);
        int w = 1 + (rand() % n);
        /* Use small modulo in half the trials to force frequent hash ties. */
        unsigned long long mod = (trial % 2 == 0) ? 15ULL : 100000ULL;
        for (int i = 0; i < n; i++) {
            hashes[i] = (unsigned long long)rand() % mod;
        }
        verify_against_brute_force(hashes, n, w);
    }
}

static int count_occurrences_for(const HashEntry *entry, int sub_id) {
    int count = 0;
    const OccurNode *occ = entry ? entry->occurrences : NULL;
    while (occ != NULL) {
        if (occ->sub_id == sub_id) {
            count++;
        }
        occ = occ->next;
    }
    return count;
}

static void test_hashtable_empty_and_not_found(void) {
    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    assert(ht != NULL);
    ht_init(ht);

    assert(ht->unique_keys == 0);
    assert(ht->total_occurrences == 0);
    assert(ht->max_chain_len == 0);
    assert(ht_load_factor(ht) == 0.0);
    assert(ht_search(ht, 99999ULL) == NULL);
    assert(ht_remove_submission(ht, 1) == 0);

    /* Invalid inputs must be rejected cleanly. */
    assert(ht_insert(NULL, 1ULL, 1, 0) == -1);
    assert(ht_insert(ht, 1ULL, -1, 0) == -1);
    assert(ht_insert(ht, 1ULL, 1, -1) == -1);

    ht_free_all(ht);
    free(ht);
}

static void test_hashtable_collisions_and_remove(void) {
    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    assert(ht != NULL);
    ht_init(ht);

    /* Three distinct keys mapping to the exact same bucket. */
    unsigned long long h1 = 100ULL;
    unsigned long long h2 = 100ULL + (unsigned long long)HT_BUCKETS;
    unsigned long long h3 = 100ULL + 2ULL * (unsigned long long)HT_BUCKETS;

    assert(ht_insert(ht, h1, 1, 2) == 0);
    assert(ht_insert(ht, h1, 1, 9) == 0);
    assert(ht_insert(ht, h1, 2, 4) == 0);
    /* Duplicate (sub_id, pos) for same hash must be rejected. */
    assert(ht_insert(ht, h1, 1, 2) == -1);

    assert(ht_insert(ht, h2, 2, 1) == 0);
    assert(ht_insert(ht, h3, 3, 7) == 0);

    assert(ht->unique_keys == 3);
    assert(ht->total_occurrences == 5);
    assert(ht->max_chain_len == 3);
    assert(ht_load_factor(ht) > 0.0);

    HashEntry *e1 = ht_search(ht, h1);
    assert(e1 != NULL);
    assert(count_occurrences_for(e1, 1) == 2);
    assert(count_occurrences_for(e1, 2) == 1);
    assert(ht_search(ht, h2) != NULL);
    assert(ht_search(ht, h3) != NULL);

    /* Removing submission 2 prunes h2 completely while keeping h1 and h3. */
    assert(ht_remove_submission(ht, 2) == 2);
    assert(ht_search(ht, h2) == NULL);
    assert(count_occurrences_for(ht_search(ht, h1), 2) == 0);
    assert(count_occurrences_for(ht_search(ht, h1), 1) == 2);
    assert(ht->unique_keys == 2);
    assert(ht->total_occurrences == 3);
    assert(ht->max_chain_len == 2);

    /* Unknown submission ID returns 0 removed. */
    assert(ht_remove_submission(ht, 404) == 0);

    /* Bulk insert & cleanup via ht_free_all. */
    for (int sub = 10; sub < 20; sub++) {
        for (int p = 0; p < 25; p++) {
            unsigned long long fp = (unsigned long long)(sub * 1000 + p * 37);
            assert(ht_insert(ht, fp, sub, p) == 0);
        }
    }
    assert(ht_remove_submission(ht, 1) == 2);
    assert(ht_remove_submission(ht, 3) == 1);
    assert(ht_search(ht, h1) == NULL);
    assert(ht_search(ht, h3) == NULL);

    ht_free_all(ht);
    assert(ht->unique_keys == 0);
    assert(ht->total_occurrences == 0);
    assert(ht->max_chain_len == 0);
    for (int i = 0; i < HT_BUCKETS; i++) {
        assert(ht->buckets[i] == NULL);
    }
    free(ht);
}

static unsigned long long naive_kgram_hash(const char *tokens, int start, int k) {
    const unsigned long long base = 257ULL;
    unsigned long long h = 0ULL;
    for (int i = 0; i < k; i++) {
        h = h * base + (unsigned char)tokens[start + i];
    }
    return h;
}

static void test_normalizer_and_rolling_hash(void) {
    char t1[MAX_TOKENS];
    char t2[MAX_TOKENS];
    char t3[MAX_TOKENS];
    int len1 = 0, len2 = 0, len3 = 0;

    const char *src_a =
        "// Sum array elements\n"
        "int sum_arr(int arr[], int n) {\n"
        "    int total = 0;\n"
        "    for (int i = 0; i < n; i++) { total += arr[i]; }\n"
        "    return total;\n"
        "}\n";

    /* Same structure, renamed variables, extra block comment & formatting changes */
    const char *src_b =
        "/* Renamed & reformatted */\n"
        "int computeTotal(int nums[], int count)\n{\n"
        "  int acc=0;\n"
        "  for(int idx=0; idx<count; idx++){\n"
        "    acc += nums[idx]; /* accumulate */\n"
        "  }\n"
        "  return acc;\n"
        "}\n";

    /* Different structure (while + if branch) */
    const char *src_c =
        "int max_val(int a[], int n) {\n"
        "    int m = a[0];\n"
        "    int i = 1;\n"
        "    while (i < n) { if (a[i] > m) m = a[i]; i++; }\n"
        "    return m;\n"
        "}\n";

    assert(normalize_buffer(src_a, t1, MAX_TOKENS, &len1) == 0);
    assert(normalize_buffer(src_b, t2, MAX_TOKENS, &len2) == 0);
    assert(normalize_buffer(src_c, t3, MAX_TOKENS, &len3) == 0);

    assert(len1 == len2 && len1 > 0);
    assert(strcmp(t1, t2) == 0);
    assert(strcmp(t1, t3) != 0);

    /* Empty / comment-only buffer -> -2 */
    assert(normalize_buffer("  // comment\n /* block */ \t\n", t3, MAX_TOKENS, &len3) == -2);
    assert(len3 == 0);

    /* Truncation / full capacity guard with canary byte */
    char small_buf[9];
    small_buf[8] = 'Z';
    int small_len = 0;
    assert(normalize_buffer(src_a, small_buf, 8, &small_len) == 1);
    assert(small_len == 7);
    assert(small_buf[7] == '\0');
    assert(small_buf[8] == 'Z');

    /* Unclosed block comment and escaped quotes must not crash */
    assert(normalize_buffer("int x = \"a\\\"//b\"; /* unclosed", t3, MAX_TOKENS, &len3) == 0);
    assert(len3 > 0);

    /* Rolling hash vs naive O(N * k) direct calculation across multiple k values */
    unsigned long long hashes[MAX_TOKENS];
    int hcount = 0;
    int ks[4] = {1, 3, 5, len1};
    for (int ki = 0; ki < 4; ki++) {
        int k = ks[ki];
        assert(compute_rolling_hashes(t1, len1, k, hashes, &hcount) == 0);
        assert(hcount == len1 - k + 1);
        for (int p = 0; p < hcount; p++) {
            assert(hashes[p] == naive_kgram_hash(t1, p, k));
        }
    }

    /* Invalid k / token_len guards */
    assert(compute_rolling_hashes(t1, len1, 0, hashes, &hcount) == -1 && hcount == 0);
    assert(compute_rolling_hashes(t1, len1, len1 + 1, hashes, &hcount) == -1 && hcount == 0);
    assert(compute_rolling_hashes(t1, 0, 3, hashes, &hcount) == -1 && hcount == 0);

    /* File loading: missing file -> -1 */
    assert(load_and_normalize_file("nonexistent_codeguard_file.c", t3, MAX_TOKENS, &len3) == -1);

    /* File loading: empty file -> -2, valid file -> 0 */
    const char *tmp_dir = getenv("TEMP");
    if (tmp_dir == NULL) {
        tmp_dir = ".";
    }
    char empty_path[512];
    char code_path[512];
    snprintf(empty_path, sizeof(empty_path), "%s/cg_test_empty.c", tmp_dir);
    snprintf(code_path, sizeof(code_path), "%s/cg_test_sample.c", tmp_dir);

    FILE *fe = fopen(empty_path, "wb");
    assert(fe != NULL);
    fclose(fe);
    assert(load_and_normalize_file(empty_path, t3, MAX_TOKENS, &len3) == -2);
    remove(empty_path);

    FILE *fc = fopen(code_path, "wb");
    assert(fc != NULL);
    fputs(src_b, fc);
    fclose(fc);
    assert(load_and_normalize_file(code_path, t3, MAX_TOKENS, &len3) == 0);
    assert(len3 == len1 && strcmp(t3, t1) == 0);
    remove(code_path);

    /* End-to-end smoke check: Normalizer -> RollingHash -> Winnowing -> HashTable */
    unsigned long long fp_a[MAX_TOKENS], fp_b[MAX_TOKENS];
    int pos_a[MAX_TOKENS], pos_b[MAX_TOKENS];
    int fp_cnt_a = 0, fp_cnt_b = 0;

    assert(compute_rolling_hashes(t1, len1, 5, hashes, &hcount) == 0);
    assert(winnow_extract(hashes, hcount, 4, fp_a, pos_a, &fp_cnt_a) == 0);
    assert(compute_rolling_hashes(t2, len2, 5, hashes, &hcount) == 0);
    assert(winnow_extract(hashes, hcount, 4, fp_b, pos_b, &fp_cnt_b) == 0);
    assert(fp_cnt_a > 0 && fp_cnt_a == fp_cnt_b);

    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    assert(ht != NULL);
    ht_init(ht);
    for (int i = 0; i < fp_cnt_a; i++) {
        assert(ht_insert(ht, fp_a[i], 1, pos_a[i]) == 0);
    }
    int matched = 0;
    for (int i = 0; i < fp_cnt_b; i++) {
        if (ht_search(ht, fp_b[i]) != NULL) {
            matched++;
        }
    }
    assert(matched == fp_cnt_b);
    ht_free_all(ht);
    free(ht);
}

int main(void) {
    test_empty_and_full();
    test_edge_cases();
    test_random_arrays();
    test_hashtable_empty_and_not_found();
    test_hashtable_collisions_and_remove();
    test_normalizer_and_rolling_hash();
    printf("All Phase 1 unit tests passed (Deque, HashTable, Normalizer, RollingHash).\n");
    return 0;
}
