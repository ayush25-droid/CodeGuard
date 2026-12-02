#ifndef HASHTABLE_H
#define HASHTABLE_H

#define HT_BUCKETS 4099  // Prime bucket count

typedef struct OccurNode {
    int sub_id;
    int pos;
    struct OccurNode* next;
} OccurNode;

typedef struct HashEntry {
    unsigned long long fp_hash;
    OccurNode* occurrences;
    struct HashEntry* next;
} HashEntry;

typedef struct {
    HashEntry* buckets[HT_BUCKETS];
    int unique_keys;
    int total_occurrences;
    int max_chain_len;
} HashTable;

void ht_init(HashTable *ht);
int ht_insert(HashTable *ht, unsigned long long fp_hash, int sub_id, int pos);
HashEntry *ht_search(const HashTable *ht, unsigned long long fp_hash);
int ht_remove_submission(HashTable *ht, int sub_id);
void ht_free_all(HashTable *ht);
double ht_load_factor(const HashTable *ht);

#endif
