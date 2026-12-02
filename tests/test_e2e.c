#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/deque.h"
#include "../src/hashtable.h"
#include "../src/normalizer.h"
#include "../src/similarity.h"

static void load_and_index(Submission *sub, int id, const char *path,
                           int k, int w, HashTable *ht) {
    memset(sub, 0, sizeof(Submission));
    sub->id = id;
    snprintf(sub->name, sizeof(sub->name), "%s", path);

    assert(load_and_normalize_file(path, sub->tokens, MAX_TOKENS, &sub->token_len) == 0);
    assert(sub->token_len >= k + w - 1);
    assert(compute_rolling_hashes(sub->tokens, sub->token_len, k, sub->hashes, &sub->hash_count) == 0);
    assert(winnow_extract(sub->hashes, sub->hash_count, w,
                          sub->fingerprints, sub->fp_positions, &sub->fp_count) == 0);
    for (int i = 0; i < sub->fp_count; i++) {
        assert(ht_insert(ht, sub->fingerprints[i], sub->id, sub->fp_positions[i]) == 0);
    }
}

int main(void) {
    const int k = 5;
    const int w = 4;

    Submission *corpus = (Submission *)calloc(4, sizeof(Submission));
    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    assert(corpus != NULL && ht != NULL);
    ht_init(ht);

    load_and_index(&corpus[0], 1, "samples/s1_original.c", k, w, ht);
    load_and_index(&corpus[1], 2, "samples/s2_renamed.c", k, w, ht);
    load_and_index(&corpus[2], 3, "samples/s3_formatted.c", k, w, ht);
    load_and_index(&corpus[3], 4, "samples/s4_independent.c", k, w, ht);

    SimilarityResult results[4];
    int n = compare_against_corpus(&corpus[0], corpus, 4, ht, results, 4);
    assert(n == 3);

    double sim_renamed = -1.0;
    double sim_formatted = -1.0;
    double sim_independent = -1.0;

    for (int i = 0; i < n; i++) {
        printf("s1 vs ID %d (%s): %.2f%% (%d shared)\n",
               results[i].sub_id, results[i].name, results[i].jaccard_pct, results[i].shared_fps);
        if (results[i].sub_id == 2) sim_renamed = results[i].jaccard_pct;
        if (results[i].sub_id == 3) sim_formatted = results[i].jaccard_pct;
        if (results[i].sub_id == 4) sim_independent = results[i].jaccard_pct;
    }

    assert(sim_renamed > 70.0 && sim_renamed <= 100.0);
    assert(sim_formatted > 70.0 && sim_formatted <= 100.0);
    assert(sim_independent >= 0.0 && sim_independent < 25.0);

    /* Verify clean removal updates similarity & hash table cleanly. */
    assert(ht_remove_submission(ht, 2) > 0);
    ht_free_all(ht);
    free(ht);
    free(corpus);

    printf("Phase 2 end-to-end sample verification passed.\n");
    return 0;
}
