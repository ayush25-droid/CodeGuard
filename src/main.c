#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "deque.h"
#include "hashtable.h"
#include "normalizer.h"
#include "similarity.h"

#define INLINE_BUF_CAP 65536

typedef struct {
    Submission *corpus;
    int corpus_count;
    HashTable *ht;
    int k;
    int w;
    double threshold_pct;
} AppState;

static int read_line_trimmed(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[--len] = '\0';
    }
    return 1;
}

static int read_int_in_range(const char *prompt, int min_v, int max_v, int *out) {
    char line[128];
    for (;;) {
        printf("%s", prompt);
        if (!read_line_trimmed(line, (int)sizeof(line))) {
            return 0;
        }
        char *p = line;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            printf("[Invalid Input] Please enter an integer between %d and %d.\n", min_v, max_v);
            continue;
        }
        char *end = NULL;
        long val = strtol(p, &end, 10);
        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0' || val < (long)min_v || val > (long)max_v) {
            printf("[Invalid Input] Enter an integer in [%d, %d].\n", min_v, max_v);
            continue;
        }
        *out = (int)val;
        return 1;
    }
}

static int read_double_in_range(const char *prompt, double min_v, double max_v, double *out) {
    char line[128];
    for (;;) {
        printf("%s", prompt);
        if (!read_line_trimmed(line, (int)sizeof(line))) {
            return 0;
        }
        char *p = line;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            printf("[Invalid Input] Please enter a number between %.1f and %.1f.\n", min_v, max_v);
            continue;
        }
        char *end = NULL;
        double val = strtod(p, &end);
        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0' || val < min_v || val > max_v) {
            printf("[Invalid Input] Enter a number in [%.1f, %.1f].\n", min_v, max_v);
            continue;
        }
        *out = val;
        return 1;
    }
}

static int find_by_id(const AppState *st, int id) {
    for (int i = 0; i < st->corpus_count; i++) {
        if (st->corpus[i].id == id) {
            return i;
        }
    }
    return -1;
}

static int find_by_name(const AppState *st, const char *name) {
    for (int i = 0; i < st->corpus_count; i++) {
        if (strcmp(st->corpus[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

static int index_submission(Submission *sub, int k, int w, HashTable *ht) {
    if (sub->token_len < k || (sub->token_len - k + 1) < w) {
        return -3;
    }
    if (compute_rolling_hashes(sub->tokens, sub->token_len, k, sub->hashes, &sub->hash_count) != 0) {
        return -1;
    }
    if (winnow_extract(sub->hashes, sub->hash_count, w, sub->fingerprints,
                       sub->fp_positions, &sub->fp_count) != 0) {
        return -1;
    }
    for (int i = 0; i < sub->fp_count; i++) {
        if (ht_insert(ht, sub->fingerprints[i], sub->id, sub->fp_positions[i]) != 0) {
            ht_remove_submission(ht, sub->id);
            return -1;
        }
    }
    return 0;
}

static void handle_register(AppState *st) {
    if (st->corpus_count >= MAX_SUBMISSIONS) {
        printf("[Full] Corpus capacity (%d submissions) reached. Remove one first.\n", MAX_SUBMISSIONS);
        return;
    }

    int id = 0;
    if (!read_int_in_range("Enter Submission ID (1..999999): ", 1, 999999, &id)) {
        return;
    }
    if (find_by_id(st, id) != -1) {
        printf("[Duplicate] Submission ID %d is already registered.\n", id);
        return;
    }

    char name[128];
    printf("Enter Submission label/filename (e.g., s1_original.c): ");
    if (!read_line_trimmed(name, (int)sizeof(name)) || name[0] == '\0') {
        printf("[Invalid Input] Submission name cannot be empty.\n");
        return;
    }
    if (find_by_name(st, name) != -1) {
        printf("[Duplicate] Submission name \"%s\" is already registered.\n", name);
        return;
    }

    int mode = 0;
    if (!read_int_in_range("Source: [1] Load .c/.cpp file  [2] Paste code inline: ", 1, 2, &mode)) {
        return;
    }

    Submission *sub = &st->corpus[st->corpus_count];
    memset(sub, 0, sizeof(Submission));
    sub->id = id;
    snprintf(sub->name, sizeof(sub->name), "%s", name);

    int norm_rc = -1;
    if (mode == 1) {
        char path[512];
        printf("Enter file path: ");
        if (!read_line_trimmed(path, (int)sizeof(path)) || path[0] == '\0') {
            printf("[Invalid Input] File path cannot be empty.\n");
            return;
        }
        norm_rc = load_and_normalize_file(path, sub->tokens, MAX_TOKENS, &sub->token_len);
        if (norm_rc == -1) {
            printf("[Not Found] Could not open or read file \"%s\".\n", path);
            return;
        }
    } else {
        char *buf = (char *)malloc(INLINE_BUF_CAP);
        if (buf == NULL) {
            printf("[Error] Memory allocation failed.\n");
            return;
        }
        size_t used = 0;
        buf[0] = '\0';
        printf("Paste code below. Enter a single line containing END to finish:\n");
        char line[1024];
        while (read_line_trimmed(line, (int)sizeof(line))) {
            if (strcmp(line, "END") == 0) {
                break;
            }
            size_t llen = strlen(line);
            if (used + llen + 2 < INLINE_BUF_CAP) {
                memcpy(buf + used, line, llen);
                used += llen;
                buf[used++] = '\n';
                buf[used] = '\0';
            }
        }
        norm_rc = normalize_buffer(buf, sub->tokens, MAX_TOKENS, &sub->token_len);
        free(buf);
    }

    if (norm_rc == -2) {
        printf("[Empty] Submission has no code tokens (empty or comments only).\n");
        return;
    }
    if (norm_rc == 1) {
        printf("[Full/Truncated] Token limit (%d) reached; input was safely truncated.\n", MAX_TOKENS - 1);
    }

    int idx_rc = index_submission(sub, st->k, st->w, st->ht);
    if (idx_rc == -3) {
        printf("[Invalid Input] Too few tokens (%d) for k=%d, w=%d (need at least %d tokens).\n",
               sub->token_len, st->k, st->w, st->k + st->w - 1);
        return;
    }
    if (idx_rc != 0) {
        printf("[Error] Failed to index submission.\n");
        return;
    }

    st->corpus_count++;
    printf("Registered ID %d (%s): %d tokens -> %d k-grams -> %d fingerprints.\n",
           sub->id, sub->name, sub->token_len, sub->hash_count, sub->fp_count);
}

static void handle_list(const AppState *st) {
    if (st->corpus_count == 0) {
        printf("[Empty] Corpus is empty.\n");
        return;
    }
    printf("\n%-6s %-28s %-8s %-8s %-12s\n", "ID", "Name", "Tokens", "Hashes", "Fingerprints");
    printf("-------------------------------------------------------------------\n");
    for (int i = 0; i < st->corpus_count; i++) {
        const Submission *s = &st->corpus[i];
        printf("%-6d %-28.28s %-8d %-8d %-12d\n",
               s->id, s->name, s->token_len, s->hash_count, s->fp_count);
    }
    printf("HashTable -> unique_keys=%d, total_occurrences=%d, max_chain=%d, load=%.4f\n",
           st->ht->unique_keys, st->ht->total_occurrences,
           st->ht->max_chain_len, ht_load_factor(st->ht));
}

static void handle_inspect(const AppState *st) {
    if (st->corpus_count == 0) {
        printf("[Empty] Corpus is empty.\n");
        return;
    }
    int id = 0;
    if (!read_int_in_range("Enter Submission ID to inspect: ", 1, 999999, &id)) {
        return;
    }
    int idx = find_by_id(st, id);
    if (idx == -1) {
        printf("[Not Found] Submission ID %d does not exist.\n", id);
        return;
    }

    const Submission *s = &st->corpus[idx];
    printf("\n--- Inspect ID %d (%s) ---\n", s->id, s->name);
    printf("Normalized tokens (%d): %.100s%s\n",
           s->token_len, s->tokens, (s->token_len > 100) ? "..." : "");

    int show_fp = (s->fp_count < 15) ? s->fp_count : 15;
    printf("Selected Winnowing Fingerprints (showing %d/%d):\n", show_fp, s->fp_count);
    for (int i = 0; i < show_fp; i++) {
        printf("  [%2d] pos=%-4d hash=0x%016llx\n", i, s->fp_positions[i], s->fingerprints[i]);
    }

    /* Live educational MonotonicDeque trace over the first few windows. */
    int trace_n = (s->hash_count < 14) ? s->hash_count : 14;
    if (trace_n >= st->w) {
        MonotonicDeque d;
        deque_init(&d, st->w);
        printf("MonotonicDeque Trace (first %d hashes, w=%d):\n", trace_n, st->w);
        for (int i = 0; i < trace_n; i++) {
            deque_pop_front_expired(&d, i - st->w + 1);
            deque_push_back_monotonic(&d, s->hashes[i], i);
            if (i >= st->w - 1) {
                DequeItem m = deque_front(&d);
                printf("  Window [%2d..%2d] -> min idx=%2d, hash=0x%016llx (deque_size=%d)\n",
                       i - st->w + 1, i, m.index, m.hash_val, d.size);
            }
        }
    }
}

static void handle_compare_one(const AppState *st) {
    if (st->corpus_count == 0) {
        printf("[Empty] Corpus is empty.\n");
        return;
    }
    if (st->corpus_count < 2) {
        printf("[Empty] Need at least 2 submissions to compare.\n");
        return;
    }
    int id = 0;
    if (!read_int_in_range("Enter Submission ID to check: ", 1, 999999, &id)) {
        return;
    }
    int idx = find_by_id(st, id);
    if (idx == -1) {
        printf("[Not Found] Submission ID %d does not exist.\n", id);
        return;
    }

    SimilarityResult *res = (SimilarityResult *)malloc((size_t)st->corpus_count * sizeof(SimilarityResult));
    if (res == NULL) {
        printf("[Error] Memory allocation failed.\n");
        return;
    }

    int count = compare_against_corpus(&st->corpus[idx], st->corpus, st->corpus_count,
                                       st->ht, res, st->corpus_count);
    if (count < 0) {
        free(res);
        printf("[Error] Comparison failed.\n");
        return;
    }

    printf("\nMatches for ID %d (%s) [threshold=%.1f%%]:\n",
           st->corpus[idx].id, st->corpus[idx].name, st->threshold_pct);
    for (int i = 0; i < count; i++) {
        const char *tag = (res[i].jaccard_pct >= st->threshold_pct) ? "FLAGGED" : "CLEAN";
        printf("  -> ID %-4d (%-24.24s): %6.2f%% (%d shared FPs) [%s]\n",
               res[i].sub_id, res[i].name, res[i].jaccard_pct, res[i].shared_fps, tag);
    }
    free(res);
}

static void handle_all_pairs(const AppState *st) {
    if (st->corpus_count < 2) {
        printf("[Empty] Need at least 2 submissions for all-pairs comparison.\n");
        return;
    }

    printf("\nAll-Pairs Jaccard Similarity (%%) [threshold=%.1f%%]:\n", st->threshold_pct);
    printf("%-8s", "ID");
    for (int j = 0; j < st->corpus_count; j++) {
        printf("%-9d", st->corpus[j].id);
    }
    printf("\n");

    int flagged = 0;
    for (int i = 0; i < st->corpus_count; i++) {
        printf("%-8d", st->corpus[i].id);
        for (int j = 0; j < st->corpus_count; j++) {
            if (i == j) {
                printf("%-9s", "100.0");
            } else {
                int shared = 0;
                double pct = compute_jaccard_similarity(&st->corpus[i], &st->corpus[j], &shared);
                printf("%-9.1f", pct);
            }
        }
        printf("\n");
    }

    printf("\nFlagged Pairs (>= %.1f%%):\n", st->threshold_pct);
    for (int i = 0; i < st->corpus_count; i++) {
        for (int j = i + 1; j < st->corpus_count; j++) {
            int shared = 0;
            double pct = compute_jaccard_similarity(&st->corpus[i], &st->corpus[j], &shared);
            if (pct >= st->threshold_pct) {
                printf("  [FLAGGED] ID %d (%s) <-> ID %d (%s): %.2f%% (%d shared FPs)\n",
                       st->corpus[i].id, st->corpus[i].name,
                       st->corpus[j].id, st->corpus[j].name, pct, shared);
                flagged++;
            }
        }
    }
    if (flagged == 0) {
        printf("  None.\n");
    }
}

static void handle_remove(AppState *st) {
    if (st->corpus_count == 0) {
        printf("[Empty] Corpus is empty.\n");
        return;
    }
    int id = 0;
    if (!read_int_in_range("Enter Submission ID to remove: ", 1, 999999, &id)) {
        return;
    }
    int idx = find_by_id(st, id);
    if (idx == -1) {
        printf("[Not Found] Submission ID %d does not exist.\n", id);
        return;
    }

    int removed_nodes = ht_remove_submission(st->ht, id);
    char removed_name[128];
    snprintf(removed_name, sizeof(removed_name), "%s", st->corpus[idx].name);

    for (int i = idx; i < st->corpus_count - 1; i++) {
        st->corpus[i] = st->corpus[i + 1];
    }
    st->corpus_count--;

    printf("Removed ID %d (%s): freed %d HashTable occurrences. Remaining unique_keys=%d, max_chain=%d.\n",
           id, removed_name, removed_nodes, st->ht->unique_keys, st->ht->max_chain_len);
}

static int naive_winnow_count(const unsigned long long *hashes, int n, int w) {
    int count = 0;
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
            count++;
            last_idx = min_idx;
        }
    }
    return count;
}

static void handle_benchmark(const AppState *st) {
    const int ns[4] = {500, 2000, 5000, 8000};
    const int ws[3] = {4, 8, 16};

    unsigned long long *hashes = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    unsigned long long *out_fp = (unsigned long long *)malloc(MAX_TOKENS * sizeof(unsigned long long));
    int *out_pos = (int *)malloc(MAX_TOKENS * sizeof(int));
    if (hashes == NULL || out_fp == NULL || out_pos == NULL) {
        free(hashes);
        free(out_fp);
        free(out_pos);
        printf("[Error] Benchmark allocation failed.\n");
        return;
    }

    unsigned long long seed = 88172645463325252ULL;
    for (int i = 0; i < MAX_TOKENS; i++) {
        seed ^= seed << 13;
        seed ^= seed >> 7;
        seed ^= seed << 17;
        hashes[i] = seed;
    }

    printf("\n=== Benchmark: Monotonic Deque O(N) vs Naive Scan O(N*w) ===\n");
    printf("%-8s %-6s %-10s %-14s %-14s %-10s\n",
           "N", "w", "FPs", "Deque(ms)", "Naive(ms)", "Speedup");
    printf("------------------------------------------------------------------\n");

    for (int ni = 0; ni < 4; ni++) {
        int n = ns[ni];
        for (int wi = 0; wi < 3; wi++) {
            int w = ws[wi];
            int reps = (n <= 2000) ? 200 : 80;
            int fp_count = 0;

            clock_t t0 = clock();
            for (int r = 0; r < reps; r++) {
                winnow_extract(hashes, n, w, out_fp, out_pos, &fp_count);
            }
            clock_t t1 = clock();

            int naive_fps = 0;
            clock_t t2 = clock();
            for (int r = 0; r < reps; r++) {
                naive_fps = naive_winnow_count(hashes, n, w);
            }
            clock_t t3 = clock();

            double deque_ms = 1000.0 * (double)(t1 - t0) / (double)CLOCKS_PER_SEC;
            double naive_ms = 1000.0 * (double)(t3 - t2) / (double)CLOCKS_PER_SEC;
            double speedup = (deque_ms > 0.0001) ? (naive_ms / deque_ms) : 0.0;

            printf("%-8d %-6d %-10d %-14.2f %-14.2f %-9.2fx%s\n",
                   n, w, fp_count, deque_ms, naive_ms, speedup,
                   (fp_count == naive_fps) ? "" : " [MISMATCH]");
        }
    }

    free(hashes);
    free(out_fp);
    free(out_pos);

    if (st->corpus_count >= 2) {
        const int ks[3] = {3, 5, 7};
        const int sws[3] = {3, 4, 5};
        Submission *a_tmp = (Submission *)malloc(sizeof(Submission));
        Submission *b_tmp = (Submission *)malloc(sizeof(Submission));
        if (a_tmp != NULL && b_tmp != NULL) {
            printf("\n(k, w) Sensitivity Check on ID %d vs ID %d:\n",
                   st->corpus[0].id, st->corpus[1].id);
            for (int i = 0; i < 3; i++) {
                *a_tmp = st->corpus[0];
                *b_tmp = st->corpus[1];
                if (compute_rolling_hashes(a_tmp->tokens, a_tmp->token_len, ks[i], a_tmp->hashes, &a_tmp->hash_count) == 0 &&
                    winnow_extract(a_tmp->hashes, a_tmp->hash_count, sws[i], a_tmp->fingerprints, a_tmp->fp_positions, &a_tmp->fp_count) == 0 &&
                    compute_rolling_hashes(b_tmp->tokens, b_tmp->token_len, ks[i], b_tmp->hashes, &b_tmp->hash_count) == 0 &&
                    winnow_extract(b_tmp->hashes, b_tmp->hash_count, sws[i], b_tmp->fingerprints, b_tmp->fp_positions, &b_tmp->fp_count) == 0) {
                    int shared = 0;
                    double pct = compute_jaccard_similarity(a_tmp, b_tmp, &shared);
                    printf("  (k=%d, w=%d) -> Jaccard=%.2f%% (%d shared FPs)\n",
                           ks[i], sws[i], pct, shared);
                }
            }
        }
        free(a_tmp);
        free(b_tmp);
    }
}

static int handle_configure_or_exit(AppState *st) {
    printf("\nSettings: k=%d, w=%d, threshold=%.1f%%\n", st->k, st->w, st->threshold_pct);
    printf("[1] Update (k, w, threshold)  [2] Exit cleanly  [0] Back\n");
    int sub_choice = 0;
    if (!read_int_in_range("Select option: ", 0, 2, &sub_choice)) {
        return 1;
    }
    if (sub_choice == 0) {
        return 0;
    }
    if (sub_choice == 2) {
        return 1;
    }

    int new_k = st->k;
    int new_w = st->w;
    double new_tau = st->threshold_pct;

    if (!read_int_in_range("New k-gram length k (1..64): ", 1, 64, &new_k)) {
        return 0;
    }
    if (!read_int_in_range("New window size w (1..4096): ", 1, DEQUE_CAP, &new_w)) {
        return 0;
    }
    if (!read_double_in_range("New similarity threshold % (0.0..100.0): ", 0.0, 100.0, &new_tau)) {
        return 0;
    }

    for (int i = 0; i < st->corpus_count; i++) {
        if (st->corpus[i].token_len < new_k || (st->corpus[i].token_len - new_k + 1) < new_w) {
            printf("[Invalid Input] Submission ID %d (%s) has only %d tokens; cannot apply k=%d, w=%d.\n",
                   st->corpus[i].id, st->corpus[i].name, st->corpus[i].token_len, new_k, new_w);
            return 0;
        }
    }

    st->k = new_k;
    st->w = new_w;
    st->threshold_pct = new_tau;

    ht_free_all(st->ht);
    for (int i = 0; i < st->corpus_count; i++) {
        if (index_submission(&st->corpus[i], st->k, st->w, st->ht) != 0) {
            printf("[Error] Failed re-indexing submission ID %d.\n", st->corpus[i].id);
            return 0;
        }
    }
    printf("Updated configuration (k=%d, w=%d, threshold=%.1f%%) and re-indexed %d submissions.\n",
           st->k, st->w, st->threshold_pct, st->corpus_count);
    return 0;
}

int main(void) {
    AppState st;
    st.corpus = (Submission *)calloc(MAX_SUBMISSIONS, sizeof(Submission));
    st.ht = (HashTable *)malloc(sizeof(HashTable));
    if (st.corpus == NULL || st.ht == NULL) {
        free(st.corpus);
        free(st.ht);
        fprintf(stderr, "Fatal: insufficient memory.\n");
        return 1;
    }
    ht_init(st.ht);
    st.corpus_count = 0;
    st.k = 5;
    st.w = 4;
    st.threshold_pct = 60.0;

    for (;;) {
        printf("\n=== CodeGuard: Winnowing Plagiarism Checker (k=%d, w=%d, tau=%.1f%%) ===\n",
               st.k, st.w, st.threshold_pct);
        printf("1. Register Submission (.c/.cpp or inline)\n");
        printf("2. List Submissions & HashTable Stats\n");
        printf("3. Inspect Submission Fingerprints (Deque Trace)\n");
        printf("4. Check Submission vs Corpus\n");
        printf("5. All-Pairs Similarity Matrix\n");
        printf("6. Remove Submission\n");
        printf("7. Run O(N) Deque vs O(N*w) Naive Benchmark\n");
        printf("8. Configure (k, w, threshold) / Exit\n");
        printf("0. Exit cleanly\n");

        int choice = -1;
        if (!read_int_in_range("> Choice: ", 0, 8, &choice)) {
            break;
        }

        switch (choice) {
            case 1: handle_register(&st); break;
            case 2: handle_list(&st); break;
            case 3: handle_inspect(&st); break;
            case 4: handle_compare_one(&st); break;
            case 5: handle_all_pairs(&st); break;
            case 6: handle_remove(&st); break;
            case 7: handle_benchmark(&st); break;
            case 8:
                if (handle_configure_or_exit(&st)) {
                    ht_free_all(st.ht);
                    free(st.ht);
                    free(st.corpus);
                    printf("Memory freed cleanly. Goodbye!\n");
                    return 0;
                }
                break;
            case 0:
                ht_free_all(st.ht);
                free(st.ht);
                free(st.corpus);
                printf("Memory freed cleanly. Goodbye!\n");
                return 0;
            default:
                break;
        }
    }

    ht_free_all(st.ht);
    free(st.ht);
    free(st.corpus);
    return 0;
}
