#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/deque.h"
#include "../src/hashtable.h"
#include "../src/normalizer.h"
#include "../src/similarity.h"

static void test_max_submissions_and_full_cleanup(void) {
    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    assert(ht != NULL);
    ht_init(ht);

    /* Simulate full MAX_SUBMISSIONS (128) corpus insert and complete removal. */
    for (int id = 1; id <= MAX_SUBMISSIONS; id++) {
        for (int p = 0; p < 10; p++) {
            unsigned long long fp = (unsigned long long)(id * 10007 + p * 31);
            assert(ht_insert(ht, fp, id, p) == 0);
        }
    }
    assert(ht->total_occurrences == MAX_SUBMISSIONS * 10);
    assert(ht->unique_keys > 0);

    for (int id = 1; id <= MAX_SUBMISSIONS; id++) {
        assert(ht_remove_submission(ht, id) == 10);
    }
    assert(ht->unique_keys == 0);
    assert(ht->total_occurrences == 0);
    assert(ht->max_chain_len == 0);

    for (int b = 0; b < HT_BUCKETS; b++) {
        assert(ht->buckets[b] == NULL);
    }

    ht_free_all(ht);
    free(ht);
}

static void test_deque_capacity_boundaries(void) {
    unsigned long long *hashes = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    unsigned long long *fp = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    int *pos = (int *)malloc(MAX_TOKENS * sizeof(int));
    assert(hashes != NULL && fp != NULL && pos != NULL);

    for (int i = 0; i < MAX_TOKENS; i++) {
        hashes[i] = (unsigned long long)(MAX_TOKENS - i);
    }

    /* Exact DEQUE_CAP window size must succeed. */
    int count = 0;
    assert(winnow_extract(hashes, MAX_TOKENS, DEQUE_CAP, fp, pos, &count) == 0);
    assert(count > 0);

    /* Above DEQUE_CAP must fail safely without writing out of bounds. */
    assert(winnow_extract(hashes, MAX_TOKENS, DEQUE_CAP + 1, fp, pos, &count) == -1);
    assert(count == 0);

    free(hashes);
    free(fp);
    free(pos);
}

static void test_token_truncation_and_short_inputs(void) {
    /* Generate a synthetic C source exceeding MAX_TOKENS tokens. */
    const int big_len = 32768;
    char *big_src = (char *)malloc((size_t)big_len);
    char *tokens = (char *)malloc(MAX_TOKENS);
    assert(big_src != NULL && tokens != NULL);

    int off = 0;
    while (off + 12 < big_len) {
        memcpy(big_src + off, "int x = 1; ", 11);
        off += 11;
    }
    big_src[off] = '\0';

    int tok_len = 0;
    int rc = normalize_buffer(big_src, tokens, MAX_TOKENS, &tok_len);
    assert(rc == 1); /* Truncated cleanly at MAX_TOKENS - 1 */
    assert(tok_len == MAX_TOKENS - 1);
    assert(tokens[tok_len] == '\0');

    /* Rolling hashes must succeed at exact MAX_TOKENS - 1 length. */
    unsigned long long *hashes = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    int hcount = 0;
    assert(hashes != NULL);
    assert(compute_rolling_hashes(tokens, tok_len, 5, hashes, &hcount) == 0);
    assert(hcount == tok_len - 5 + 1);

    /* Short snippet fewer than k tokens must fail cleanly. */
    char short_tok[MAX_TOKENS];
    int short_len = 0;
    assert(normalize_buffer("int a;", short_tok, MAX_TOKENS, &short_len) == 0);
    assert(short_len < 5);
    assert(compute_rolling_hashes(short_tok, short_len, 5, hashes, &hcount) == -1);

    free(hashes);
    free(tokens);
    free(big_src);
}

int main(void) {
    test_max_submissions_and_full_cleanup();
    test_deque_capacity_boundaries();
    test_token_truncation_and_short_inputs();
    printf("All adversarial edge-case unit tests passed.\n");
    return 0;
}
