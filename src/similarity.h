#ifndef SIMILARITY_H
#define SIMILARITY_H

#include "normalizer.h"
#include "hashtable.h"

typedef struct {
    int sub_id;
    char name[128];
    int shared_fps;
    double jaccard_pct;
} SimilarityResult;

double compute_jaccard_similarity(const Submission *a, const Submission *b, int *out_shared);
int compare_against_corpus(const Submission *target, const Submission *corpus, int corpus_count,
                           const HashTable *ht, SimilarityResult *results, int max_results);

#endif
