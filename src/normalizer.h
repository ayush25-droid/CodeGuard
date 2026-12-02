#ifndef NORMALIZER_H
#define NORMALIZER_H

#define MAX_TOKENS 8192
#define MAX_SUBMISSIONS 128

typedef struct {
    int id;                 // Unique submission ID
    char name[128];         // Filename / label
    char tokens[MAX_TOKENS];
    int token_len;
    unsigned long long hashes[MAX_TOKENS];
    int hash_count;         // token_len - k + 1
    unsigned long long fingerprints[MAX_TOKENS];
    int fp_positions[MAX_TOKENS];
    int fp_count;
} Submission;

int load_and_normalize_file(const char *filepath, char *out_tokens, int max_tokens, int *out_len);
int normalize_buffer(const char *src, char *out_tokens, int max_tokens, int *out_len);
int compute_rolling_hashes(const char *tokens, int token_len, int k, unsigned long long *out_hashes, int *out_count);

#endif
