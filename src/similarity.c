#include "similarity.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void sort_u64(unsigned long long *arr, int n) {
    for (int i = 1; i < n; i++) {
        unsigned long long key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/* Returns unique fingerprint count in out_unique (caller provides n-sized buffer), or -1 on error. */
static int extract_unique_fps(const unsigned long long *fps, int n, unsigned long long *out_unique) {
    if (n <= 0) {
        return 0;
    }
    if (fps == NULL || out_unique == NULL) {
        return -1;
    }

    memcpy(out_unique, fps, (size_t)n * sizeof(unsigned long long));
    sort_u64(out_unique, n);

    int unique_count = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0 || out_unique[i] != out_unique[i - 1]) {
            out_unique[unique_count++] = out_unique[i];
        }
    }
    return unique_count;
}

static int count_unique_only(const unsigned long long *fps, int n) {
    if (fps == NULL || n <= 0) {
        return 0;
    }
    unsigned long long *tmp = (unsigned long long *)malloc((size_t)n * sizeof(unsigned long long));
    if (tmp == NULL) {
        return -1;
    }
    int unique_count = extract_unique_fps(fps, n, tmp);
    free(tmp);
    return unique_count;
}

double compute_jaccard_similarity(const Submission *a, const Submission *b, int *out_shared) {
    if (out_shared != NULL) {
        *out_shared = 0;
    }
    if (a == NULL || b == NULL || a->fp_count <= 0 || b->fp_count <= 0) {
        return 0.0;
    }

    unsigned long long *ua = (unsigned long long *)malloc((size_t)a->fp_count * sizeof(unsigned long long));
    unsigned long long *ub = (unsigned long long *)malloc((size_t)b->fp_count * sizeof(unsigned long long));
    if (ua == NULL || ub == NULL) {
        free(ua);
        free(ub);
        return 0.0;
    }

    int len_a = extract_unique_fps(a->fingerprints, a->fp_count, ua);
    int len_b = extract_unique_fps(b->fingerprints, b->fp_count, ub);

    int i = 0, j = 0, shared = 0;
    while (i < len_a && j < len_b) {
        if (ua[i] == ub[j]) {
            shared++;
            i++;
            j++;
        } else if (ua[i] < ub[j]) {
            i++;
        } else {
            j++;
        }
    }

    free(ua);
    free(ub);

    if (out_shared != NULL) {
        *out_shared = shared;
    }

    int union_count = len_a + len_b - shared;
    if (union_count <= 0) {
        return 0.0;
    }
    return 100.0 * (double)shared / (double)union_count;
}

static void sort_results_desc(SimilarityResult *results, int n) {
    for (int i = 1; i < n; i++) {
        SimilarityResult key = results[i];
        int j = i - 1;
        while (j >= 0 &&
               (results[j].jaccard_pct < key.jaccard_pct ||
                (results[j].jaccard_pct == key.jaccard_pct && results[j].shared_fps < key.shared_fps) ||
                (results[j].jaccard_pct == key.jaccard_pct && results[j].shared_fps == key.shared_fps &&
                 results[j].sub_id > key.sub_id))) {
            results[j + 1] = results[j];
            j--;
        }
        results[j + 1] = key;
    }
}

int compare_against_corpus(const Submission *target, const Submission *corpus, int corpus_count,
                           const HashTable *ht, SimilarityResult *results, int max_results) {
    if (target == NULL || corpus == NULL || ht == NULL || results == NULL ||
        corpus_count <= 0 || max_results <= 0) {
        return -1;
    }
    if (target->fp_count <= 0) {
        return 0;
    }

    unsigned long long *unique_target =
        (unsigned long long *)malloc((size_t)target->fp_count * sizeof(unsigned long long));
    int *shared_counts = (int *)calloc((size_t)corpus_count, sizeof(int));
    int *last_fp_seen = (int *)malloc((size_t)corpus_count * sizeof(int));
    int *other_unique = (int *)malloc((size_t)corpus_count * sizeof(int));

    if (unique_target == NULL || shared_counts == NULL || last_fp_seen == NULL || other_unique == NULL) {
        free(unique_target);
        free(shared_counts);
        free(last_fp_seen);
        free(other_unique);
        return -1;
    }

    int target_unique = extract_unique_fps(target->fingerprints, target->fp_count, unique_target);
    if (target_unique <= 0) {
        free(unique_target);
        free(shared_counts);
        free(last_fp_seen);
        free(other_unique);
        return (target_unique < 0) ? -1 : 0;
    }

    for (int c = 0; c < corpus_count; c++) {
        last_fp_seen[c] = -1;
        if (corpus[c].id == target->id) {
            other_unique[c] = 0;
        } else {
            other_unique[c] = count_unique_only(corpus[c].fingerprints, corpus[c].fp_count);
            if (other_unique[c] < 0) {
                free(unique_target);
                free(shared_counts);
                free(last_fp_seen);
                free(other_unique);
                return -1;
            }
        }
    }

    /* Query each unique target fingerprint once in O(1) average time and
     * count at most one match per target-corpus pair to prevent >100% Jaccard. */
    for (int fp_idx = 0; fp_idx < target_unique; fp_idx++) {
        HashEntry *entry = ht_search(ht, unique_target[fp_idx]);
        if (entry == NULL) {
            continue;
        }
        OccurNode *occ = entry->occurrences;
        while (occ != NULL) {
            if (occ->sub_id != target->id) {
                for (int c = 0; c < corpus_count; c++) {
                    if (corpus[c].id == occ->sub_id) {
                        if (last_fp_seen[c] != fp_idx) {
                            shared_counts[c]++;
                            last_fp_seen[c] = fp_idx;
                        }
                        break;
                    }
                }
            }
            occ = occ->next;
        }
    }

    SimilarityResult *all_res =
        (SimilarityResult *)malloc((size_t)corpus_count * sizeof(SimilarityResult));
    if (all_res == NULL) {
        free(unique_target);
        free(shared_counts);
        free(last_fp_seen);
        free(other_unique);
        return -1;
    }

    int count = 0;
    for (int c = 0; c < corpus_count; c++) {
        if (corpus[c].id == target->id) {
            continue;
        }
        int shared = shared_counts[c];
        int union_cnt = target_unique + other_unique[c] - shared;
        double pct = (union_cnt > 0) ? (100.0 * (double)shared / (double)union_cnt) : 0.0;

        all_res[count].sub_id = corpus[c].id;
        snprintf(all_res[count].name, sizeof(all_res[count].name), "%s", corpus[c].name);
        all_res[count].shared_fps = shared;
        all_res[count].jaccard_pct = pct;
        count++;
    }

    sort_results_desc(all_res, count);
    int out_n = (count < max_results) ? count : max_results;
    for (int i = 0; i < out_n; i++) {
        results[i] = all_res[i];
    }

    free(all_res);
    free(unique_target);
    free(shared_counts);
    free(last_fp_seen);
    free(other_unique);
    return out_n;
}
