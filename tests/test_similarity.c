#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/hashtable.h"
#include "../src/normalizer.h"
#include "../src/similarity.h"

static void test_duplicate_fingerprint_dedup(void) {
    Submission *corpus = (Submission *)calloc(3, sizeof(Submission));
    assert(corpus != NULL);

    /* Sub 1 has repeated identical fingerprints across multiple positions. */
    corpus[0].id = 1;
    strcpy(corpus[0].name, "sub1_repeated.c");
    corpus[0].fingerprints[0] = 111ULL;
    corpus[0].fingerprints[1] = 111ULL;
    corpus[0].fingerprints[2] = 111ULL;
    corpus[0].fingerprints[3] = 222ULL;
    corpus[0].fp_count = 4;

    /* Sub 2 also repeats 111ULL at multiple positions and shares {111, 222}. */
    corpus[1].id = 2;
    strcpy(corpus[1].name, "sub2_repeated.c");
    corpus[1].fingerprints[0] = 111ULL;
    corpus[1].fingerprints[1] = 111ULL;
    corpus[1].fingerprints[2] = 222ULL;
    corpus[1].fingerprints[3] = 222ULL;
    corpus[1].fp_count = 4;

    /* Sub 3 shares only 111ULL plus one distinct fingerprint 333ULL. */
    corpus[2].id = 3;
    strcpy(corpus[2].name, "sub3_partial.c");
    corpus[2].fingerprints[0] = 111ULL;
    corpus[2].fingerprints[1] = 333ULL;
    corpus[2].fp_count = 2;

    int shared = -1;
    double pct12 = compute_jaccard_similarity(&corpus[0], &corpus[1], &shared);
    assert(shared == 2);
    assert(fabs(pct12 - 100.0) < 1e-9);

    double pct13 = compute_jaccard_similarity(&corpus[0], &corpus[2], &shared);
    assert(shared == 1);
    /* Unique sets: {111, 222} and {111, 333} -> 1 / 3 = 33.333...% */
    assert(fabs(pct13 - (100.0 / 3.0)) < 1e-6);

    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    assert(ht != NULL);
    ht_init(ht);
    for (int c = 0; c < 3; c++) {
        for (int p = 0; p < corpus[c].fp_count; p++) {
            assert(ht_insert(ht, corpus[c].fingerprints[p], corpus[c].id, p) == 0);
        }
    }

    SimilarityResult results[4];
    int n = compare_against_corpus(&corpus[0], corpus, 3, ht, results, 4);
    assert(n == 2);
    assert(results[0].sub_id == 2);
    assert(results[0].shared_fps == 2);
    assert(fabs(results[0].jaccard_pct - 100.0) < 1e-9);
    assert(results[1].sub_id == 3);
    assert(results[1].shared_fps == 1);
    assert(fabs(results[1].jaccard_pct - (100.0 / 3.0)) < 1e-6);

    /* Edge cases: invalid inputs and empty target */
    assert(compare_against_corpus(NULL, corpus, 3, ht, results, 4) == -1);
    assert(compute_jaccard_similarity(NULL, &corpus[1], &shared) == 0.0 && shared == 0);

    Submission empty_sub;
    memset(&empty_sub, 0, sizeof(empty_sub));
    empty_sub.id = 99;
    assert(compare_against_corpus(&empty_sub, corpus, 3, ht, results, 4) == 0);

    ht_free_all(ht);
    free(ht);
    free(corpus);
}

int main(void) {
    test_duplicate_fingerprint_dedup();
    printf("All similarity deduplication tests passed.\n");
    return 0;
}
