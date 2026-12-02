#include "hashtable.h"
#include <stdlib.h>

static unsigned int ht_bucket_index(unsigned long long fp_hash) {
    return (unsigned int)(fp_hash % (unsigned long long)HT_BUCKETS);
}

void ht_init(HashTable *ht) {
    if (ht == NULL) {
        return;
    }
    for (int i = 0; i < HT_BUCKETS; i++) {
        ht->buckets[i] = NULL;
    }
    ht->unique_keys = 0;
    ht->total_occurrences = 0;
    ht->max_chain_len = 0;
}

HashEntry *ht_search(const HashTable *ht, unsigned long long fp_hash) {
    if (ht == NULL) {
        return NULL;
    }
    unsigned int idx = ht_bucket_index(fp_hash);
    HashEntry *cur = ht->buckets[idx];
    while (cur != NULL) {
        if (cur->fp_hash == fp_hash) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

int ht_insert(HashTable *ht, unsigned long long fp_hash, int sub_id, int pos) {
    if (ht == NULL || sub_id < 0 || pos < 0) {
        return -1;
    }

    unsigned int idx = ht_bucket_index(fp_hash);
    HashEntry *entry = ht->buckets[idx];
    int chain_len = 0;

    while (entry != NULL) {
        chain_len++;
        if (entry->fp_hash == fp_hash) {
            /* Guard against exact duplicate (sub_id, pos) registration. */
            OccurNode *occ = entry->occurrences;
            while (occ != NULL) {
                if (occ->sub_id == sub_id && occ->pos == pos) {
                    return -1;
                }
                occ = occ->next;
            }
            OccurNode *node = (OccurNode *)malloc(sizeof(OccurNode));
            if (node == NULL) {
                return -1;
            }
            node->sub_id = sub_id;
            node->pos = pos;
            node->next = entry->occurrences;
            entry->occurrences = node;
            ht->total_occurrences++;
            return 0;
        }
        entry = entry->next;
    }

    HashEntry *new_entry = (HashEntry *)malloc(sizeof(HashEntry));
    OccurNode *new_node = (OccurNode *)malloc(sizeof(OccurNode));
    if (new_entry == NULL || new_node == NULL) {
        free(new_entry);
        free(new_node);
        return -1;
    }

    new_node->sub_id = sub_id;
    new_node->pos = pos;
    new_node->next = NULL;

    new_entry->fp_hash = fp_hash;
    new_entry->occurrences = new_node;
    new_entry->next = ht->buckets[idx];
    ht->buckets[idx] = new_entry;

    ht->unique_keys++;
    ht->total_occurrences++;
    if (chain_len + 1 > ht->max_chain_len) {
        ht->max_chain_len = chain_len + 1;
    }
    return 0;
}

int ht_remove_submission(HashTable *ht, int sub_id) {
    if (ht == NULL) {
        return -1;
    }

    int removed = 0;
    int max_chain = 0;

    for (int i = 0; i < HT_BUCKETS; i++) {
        HashEntry *entry = ht->buckets[i];
        HashEntry *prev_entry = NULL;
        int chain_len = 0;

        while (entry != NULL) {
            OccurNode *occ = entry->occurrences;
            OccurNode *prev_occ = NULL;

            while (occ != NULL) {
                if (occ->sub_id == sub_id) {
                    OccurNode *to_free = occ;
                    if (prev_occ == NULL) {
                        entry->occurrences = occ->next;
                    } else {
                        prev_occ->next = occ->next;
                    }
                    occ = occ->next;
                    free(to_free);
                    ht->total_occurrences--;
                    removed++;
                } else {
                    prev_occ = occ;
                    occ = occ->next;
                }
            }

            if (entry->occurrences == NULL) {
                /* Prune empty HashEntry so dead keys do not leak or skew load. */
                HashEntry *to_free_entry = entry;
                if (prev_entry == NULL) {
                    ht->buckets[i] = entry->next;
                } else {
                    prev_entry->next = entry->next;
                }
                entry = entry->next;
                free(to_free_entry);
                ht->unique_keys--;
            } else {
                chain_len++;
                prev_entry = entry;
                entry = entry->next;
            }
        }

        if (chain_len > max_chain) {
            max_chain = chain_len;
        }
    }

    ht->max_chain_len = max_chain;
    return removed;
}

void ht_free_all(HashTable *ht) {
    if (ht == NULL) {
        return;
    }
    for (int i = 0; i < HT_BUCKETS; i++) {
        HashEntry *entry = ht->buckets[i];
        while (entry != NULL) {
            HashEntry *next_entry = entry->next;
            OccurNode *occ = entry->occurrences;
            while (occ != NULL) {
                OccurNode *next_occ = occ->next;
                free(occ);
                occ = next_occ;
            }
            free(entry);
            entry = next_entry;
        }
        ht->buckets[i] = NULL;
    }
    ht->unique_keys = 0;
    ht->total_occurrences = 0;
    ht->max_chain_len = 0;
}

double ht_load_factor(const HashTable *ht) {
    if (ht == NULL) {
        return 0.0;
    }
    return (double)ht->unique_keys / (double)HT_BUCKETS;
}
