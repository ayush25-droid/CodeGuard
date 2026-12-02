#include "normalizer.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *word;
    char token;
} KeywordMap;

static const KeywordMap KEYWORDS[] = {
    {"int", 'T'},      {"long", 'T'},   {"short", 'T'},   {"char", 'T'},
    {"float", 'T'},    {"double", 'T'}, {"void", 'T'},    {"bool", 'T'},
    {"if", 'I'},       {"else", 'E'},   {"for", 'F'},     {"while", 'W'},
    {"do", 'D'},       {"switch", 'H'}, {"case", 'A'},    {"break", 'B'},
    {"continue", 'G'}, {"return", 'R'}, {"struct", 'K'},  {"typedef", 'K'},
    {"const", 'K'},    {"static", 'K'}, {"sizeof", 'K'},  {"class", 'K'},
    {"public", 'K'},   {"private", 'K'}
};

static char map_word_token(const char *word, int len) {
    int count = (int)(sizeof(KEYWORDS) / sizeof(KEYWORDS[0]));
    for (int i = 0; i < count; i++) {
        if ((int)strlen(KEYWORDS[i].word) == len &&
            strncmp(word, KEYWORDS[i].word, (size_t)len) == 0) {
            return KEYWORDS[i].token;
        }
    }
    return 'V'; /* Collapse all user identifiers for rename invariance. */
}

static int append_token(char *out, int max_tokens, int *len, char tok) {
    if (*len >= max_tokens - 1) {
        return 0;
    }
    out[(*len)++] = tok;
    return 1;
}

int normalize_buffer(const char *src, char *out_tokens, int max_tokens, int *out_len) {
    if (src == NULL || out_tokens == NULL || out_len == NULL || max_tokens <= 1) {
        return -1;
    }

    int len = 0;
    int truncated = 0;
    int i = 0;

    while (src[i] != '\0') {
        unsigned char ch = (unsigned char)src[i];

        if (isspace(ch)) {
            i++;
        } else if (src[i] == '/' && src[i + 1] == '/') {
            i += 2;
            while (src[i] != '\0' && src[i] != '\n') {
                i++;
            }
        } else if (src[i] == '/' && src[i + 1] == '*') {
            i += 2;
            while (src[i] != '\0' && !(src[i] == '*' && src[i + 1] == '/')) {
                i++;
            }
            if (src[i] != '\0') {
                i += 2;
            }
        } else if (src[i] == '"' || src[i] == '\'') {
            char quote = src[i++];
            while (src[i] != '\0' && src[i] != quote) {
                if (src[i] == '\\' && src[i + 1] != '\0') {
                    i++;
                }
                i++;
            }
            if (src[i] == quote) {
                i++;
            }
            if (!append_token(out_tokens, max_tokens, &len, (quote == '"') ? 'S' : 'C')) {
                truncated = 1;
                break;
            }
        } else if (isalpha(ch) || ch == '_') {
            int start = i;
            while (isalnum((unsigned char)src[i]) || src[i] == '_') {
                i++;
            }
            if (!append_token(out_tokens, max_tokens, &len, map_word_token(src + start, i - start))) {
                truncated = 1;
                break;
            }
        } else if (isdigit(ch)) {
            while (isalnum((unsigned char)src[i]) || src[i] == '.') {
                i++;
            }
            if (!append_token(out_tokens, max_tokens, &len, 'N')) {
                truncated = 1;
                break;
            }
        } else {
            if (!append_token(out_tokens, max_tokens, &len, src[i])) {
                truncated = 1;
                break;
            }
            i++;
        }
    }

    out_tokens[len] = '\0';
    *out_len = len;
    if (len == 0) {
        return -2;
    }
    return truncated ? 1 : 0;
}

int load_and_normalize_file(const char *filepath, char *out_tokens, int max_tokens, int *out_len) {
    if (filepath == NULL || out_tokens == NULL || out_len == NULL || max_tokens <= 1) {
        return -1;
    }
    *out_len = 0;

    FILE *fp = fopen(filepath, "rb");
    if (fp == NULL) {
        return -1;
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return -1;
    }
    long size = ftell(fp);
    if (size < 0) {
        fclose(fp);
        return -1;
    }
    if (size == 0) {
        fclose(fp);
        return -2;
    }
    rewind(fp);

    char *buf = (char *)malloc((size_t)size + 1U);
    if (buf == NULL) {
        fclose(fp);
        return -1;
    }
    size_t read_bytes = fread(buf, 1, (size_t)size, fp);
    fclose(fp);
    buf[read_bytes] = '\0';

    int rc = normalize_buffer(buf, out_tokens, max_tokens, out_len);
    free(buf);
    return rc;
}

int compute_rolling_hashes(const char *tokens, int token_len, int k,
                           unsigned long long *out_hashes, int *out_count) {
    if (tokens == NULL || out_hashes == NULL || out_count == NULL) {
        return -1;
    }
    *out_count = 0;
    if (token_len <= 0 || k <= 0 || k > token_len || token_len > MAX_TOKENS) {
        return -1;
    }

    const unsigned long long base = 257ULL;
    unsigned long long h = 0ULL;
    unsigned long long power = 1ULL;

    for (int i = 0; i < k; i++) {
        h = h * base + (unsigned char)tokens[i];
        if (i > 0) {
            power *= base;
        }
    }
    out_hashes[0] = h;

    for (int i = k; i < token_len; i++) {
        h -= (unsigned char)tokens[i - k] * power;
        h = h * base + (unsigned char)tokens[i];
        out_hashes[i - k + 1] = h;
    }

    *out_count = token_len - k + 1;
    return 0;
}
