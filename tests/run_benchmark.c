#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../src/deque.h"
#include "../src/hashtable.h"
#include "../src/normalizer.h"
#include "../src/similarity.h"

static int naive_winnow(const unsigned long long *hashes, int n, int w,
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
    return 0;
}

static void build_sub_from_file(Submission *sub, int id, const char *path, int k, int w) {
    memset(sub, 0, sizeof(Submission));
    sub->id = id;
    snprintf(sub->name, sizeof(sub->name), "%s", path);
    assert(load_and_normalize_file(path, sub->tokens, MAX_TOKENS, &sub->token_len) == 0);
    assert(compute_rolling_hashes(sub->tokens, sub->token_len, k, sub->hashes, &sub->hash_count) == 0);
    assert(winnow_extract(sub->hashes, sub->hash_count, w,
                          sub->fingerprints, sub->fp_positions, &sub->fp_count) == 0);
}

static void build_sub_from_buf(Submission *sub, int id, const char *name, const char *code, int k, int w) {
    memset(sub, 0, sizeof(Submission));
    sub->id = id;
    snprintf(sub->name, sizeof(sub->name), "%s", name);
    assert(normalize_buffer(code, sub->tokens, MAX_TOKENS, &sub->token_len) == 0);
    assert(compute_rolling_hashes(sub->tokens, sub->token_len, k, sub->hashes, &sub->hash_count) == 0);
    assert(winnow_extract(sub->hashes, sub->hash_count, w,
                          sub->fingerprints, sub->fp_positions, &sub->fp_count) == 0);
}

static void run_runtime_benchmark(void) {
    const int ns[4] = {500, 2000, 5000, 8000};
    const int ws[5] = {4, 8, 16, 64, 256};

    unsigned long long *hashes = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    unsigned long long *fp_d = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    unsigned long long *fp_n = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    int *pos_d = (int *)malloc(MAX_TOKENS * sizeof(int));
    int *pos_n = (int *)malloc(MAX_TOKENS * sizeof(int));
    assert(hashes && fp_d && fp_n && pos_d && pos_n);

    unsigned long long seed = 88172645463325252ULL;
    for (int i = 0; i < MAX_TOKENS; i++) {
        seed ^= seed << 13;
        seed ^= seed >> 7;
        seed ^= seed << 17;
        hashes[i] = seed;
    }

    printf("=== 1. Runtime Benchmark (-O2): Monotonic Deque O(N) vs Naive Scan O(N*w) ===\n");
    printf("%-6s %-6s %-6s %-8s %-12s %-12s %-9s\n",
           "N", "w", "Reps", "FPs", "Deque(ms)", "Naive(ms)", "Speedup");
    printf("--------------------------------------------------------------------\n");

    volatile unsigned long long sink = 0;
    for (int ni = 0; ni < 4; ni++) {
        int n = ns[ni];
        for (int wi = 0; wi < 5; wi++) {
            int w = ws[wi];
            int reps = (n <= 2000) ? 1000 : 400;
            int cnt_d = 0, cnt_n = 0;

            clock_t t0 = clock();
            for (int r = 0; r < reps; r++) {
                winnow_extract(hashes, n, w, fp_d, pos_d, &cnt_d);
                sink ^= fp_d[0];
            }
            clock_t t1 = clock();

            clock_t t2 = clock();
            for (int r = 0; r < reps; r++) {
                naive_winnow(hashes, n, w, fp_n, pos_n, &cnt_n);
                sink ^= fp_n[0];
            }
            clock_t t3 = clock();

            assert(cnt_d == cnt_n);
            double deque_ms = 1000.0 * (double)(t1 - t0) / (double)CLOCKS_PER_SEC;
            double naive_ms = 1000.0 * (double)(t3 - t2) / (double)CLOCKS_PER_SEC;
            double speedup = (deque_ms > 0.0) ? (naive_ms / deque_ms) : 0.0;

            printf("%-6d %-6d %-6d %-8d %-12.2f %-12.2f %-8.2fx\n",
                   n, w, reps, cnt_d, deque_ms, naive_ms, speedup);
        }
    }
    (void)sink;

    free(hashes);
    free(fp_d);
    free(fp_n);
    free(pos_d);
    free(pos_n);
}

static void run_perturbation_benchmark(void) {
    const char *deadcode_variant =
        "#include <stdio.h>\n"
        "int binary_search(const int arr[], int n, int target) {\n"
        "    int low = 0;\n"
        "    int high = n - 1;\n"
        "    int unused_flag = 0;\n"
        "    while (low <= high) {\n"
        "        int mid = low + (high - low) / 2;\n"
        "        if (arr[mid] == target) {\n"
        "            return mid;\n"
        "        } else if (arr[mid] < target) {\n"
        "            low = mid + 1;\n"
        "        } else {\n"
        "            high = mid - 1;\n"
        "        }\n"
        "    }\n"
        "    unused_flag = unused_flag + 1;\n"
        "    return -1;\n"
        "}\n"
        "int count_above_threshold(const int arr[], int n, int limit) {\n"
        "    int count = 0;\n"
        "    for (int i = 0; i < n; i++) {\n"
        "        if (arr[i] > limit) { count++; }\n"
        "    }\n"
        "    return count;\n"
        "}\n"
        "int main(void) {\n"
        "    int nums[6] = {2, 5, 8, 12, 16, 23};\n"
        "    int idx = binary_search(nums, 6, 12);\n"
        "    int above = count_above_threshold(nums, 6, 10);\n"
        "    int checksum = idx + above;\n"
        "    printf(\"idx=%d above=%d\\n\", idx, above);\n"
        "    return checksum * 0;\n"
        "}\n";

    const int ks[4] = {3, 5, 7, 9};
    const int ws[4] = {3, 4, 5, 6};

    Submission *s1 = (Submission *)malloc(sizeof(Submission));
    Submission *s2 = (Submission *)malloc(sizeof(Submission));
    Submission *s3 = (Submission *)malloc(sizeof(Submission));
    Submission *s_dead = (Submission *)malloc(sizeof(Submission));
    Submission *s4 = (Submission *)malloc(sizeof(Submission));
    assert(s1 && s2 && s3 && s_dead && s4);

    printf("\n=== 2. (k, w) Perturbation Robustness (Jaccard %% vs s1_original.c) ===\n");
    printf("%-9s %-14s %-14s %-14s %-14s\n",
           "(k, w)", "s2_renamed", "s3_formatted", "s1_deadcode", "s4_indep");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < 4; i++) {
        int k = ks[i];
        int w = ws[i];
        build_sub_from_file(s1, 1, "samples/s1_original.c", k, w);
        build_sub_from_file(s2, 2, "samples/s2_renamed.c", k, w);
        build_sub_from_file(s3, 3, "samples/s3_formatted.c", k, w);
        build_sub_from_buf(s_dead, 5, "s1_deadcode.c", deadcode_variant, k, w);
        build_sub_from_file(s4, 4, "samples/s4_independent.c", k, w);

        int sh = 0;
        double p2 = compute_jaccard_similarity(s1, s2, &sh);
        double p3 = compute_jaccard_similarity(s1, s3, &sh);
        double pd = compute_jaccard_similarity(s1, s_dead, &sh);
        double p4 = compute_jaccard_similarity(s1, s4, &sh);

        printf("(%d, %d)    %6.2f%%        %6.2f%%        %6.2f%%        %6.2f%%\n",
               k, w, p2, p3, pd, p4);
    }

    free(s1);
    free(s2);
    free(s3);
    free(s_dead);
    free(s4);
}

static void run_hashtable_health_benchmark(void) {
    const int counts[4] = {4, 32, 64, 128};
    printf("\n=== 3. Hash Table Health Across Corpus Sizes (HT_BUCKETS=%d, k=5, w=4) ===\n",
           HT_BUCKETS);
    printf("%-12s %-14s %-14s %-12s %-10s\n",
           "Submissions", "UniqueKeys", "Occurrences", "LoadFactor", "MaxChain");
    printf("--------------------------------------------------------------------\n");

    Submission *base = (Submission *)malloc(4 * sizeof(Submission));
    assert(base != NULL);
    build_sub_from_file(&base[0], 1, "samples/s1_original.c", 5, 4);
    build_sub_from_file(&base[1], 2, "samples/s2_renamed.c", 5, 4);
    build_sub_from_file(&base[2], 3, "samples/s3_formatted.c", 5, 4);
    build_sub_from_file(&base[3], 4, "samples/s4_independent.c", 5, 4);

    for (int ci = 0; ci < 4; ci++) {
        int m = counts[ci];
        HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
        assert(ht != NULL);
        ht_init(ht);

        for (int s = 0; s < m; s++) {
            const Submission *src = &base[s % 4];
            /* Perturb fingerprint hashes per virtual group of 4 to model diverse class files. */
            unsigned long long salt = (unsigned long long)(s / 4) * 0x9e3779b97f4a7c15ULL;
            for (int p = 0; p < src->fp_count; p++) {
                assert(ht_insert(ht, src->fingerprints[p] ^ salt, s + 1, src->fp_positions[p]) == 0);
            }
        }

        printf("%-12d %-14d %-14d %-12.4f %-10d\n",
               m, ht->unique_keys, ht->total_occurrences,
               ht_load_factor(ht), ht->max_chain_len);

        ht_free_all(ht);
        free(ht);
    }
    free(base);
}

int main(void) {
    run_runtime_benchmark();
    run_perturbation_benchmark();
    run_hashtable_health_benchmark();
    return 0;
}
