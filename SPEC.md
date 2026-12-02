# SPEC: CodeGuard — Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)

**Course:** 1BAI303 · Data Structures and Applications · III Semester · 2026–27  
**Language:** C (C11) or C++ (C++17) — **strictly NO STL containers or library collections** (`std::vector`, `std::deque`, `std::list`, `std::unordered_map`, `std::map`, `std::set`, etc. are forbidden for all core structures; use raw structs, fixed/dynamic arrays, and manual linked nodes).  
**Interface:** Menu-driven CLI program  
**Team Size:** 3 students — Ayush Aditya (`1DS25AI017`), Devesh Jajodia (`1DS25AI029`), Ayush Kumar Rai (`1DS25AI019`) (see Section 7 for module ownership & viva split)

---

## 1. Problem Statement & Real-Life Fit

Programming lab instructors need a fast, offline way to detect structural copying across student `.c`/`.cpp` submissions even when students rename variables, alter indentation, or change comments.

- **Naive approach failure:** Brute-force substring matching across pairs of files takes $O(M^2 \cdot N^2)$ (where $M$ is submission count and $N$ is token length), and exact whole-file hashing fails on even a 1-character variable rename.
- **Winnowing solution:**
  1. Strip comments/whitespace and normalize identifiers/keywords into a compact token stream.
  2. Compute rolling polynomial $k$-gram hashes over the token stream in $O(N)$.
  3. Run a **Custom Array-Backed Monotonic Deque** of window size $w$ to select guaranteed document fingerprints in **$O(N)$ amortized** time (instead of $O(N \cdot w)$ nested window scans).
  4. Index fingerprints in a **Custom Chained Hash Table** for **$O(1)$ average** insertion and cross-submission collision lookup.

> **Design Rule ("Heart of the Program"):** Keep the token normalizer minimal and deterministic (~60–80 lines) so the **Monotonic Deque** and **Chained Hash Table** perform the core algorithmic work and remain the focus of the code and viva.

---

## 2. Scope

### Must-Have (Required for 10/10 Rubric)
- [ ] **Custom Array-Backed Monotonic Deque** (`init`, `push_back`, `pop_back`, `pop_front`, `front`, `isEmpty`, `isFull`, `clear`).
- [ ] **Custom Chained Hash Table** (`init`, `insert`, `search`, `remove`, `clear`, load-factor & collision-chain stats).
- [ ] **Lightweight C/C++ Token Normalizer + Rolling $k$-Gram Hasher** (strips `//` and `/* */` comments, whitespace; maps keywords/operators/identifiers to compact tokens).
- [ ] **Menu-Driven CLI** supporting:
  1. Load / register a submission from `.c`/`.cpp` file (or paste code snippet for quick live demo)
  2. List registered submissions (ID, filename, token count, fingerprint count)
  3. Inspect a submission's fingerprints & deque trace (educational demo mode)
  4. Check one submission against the corpus (ranked similarity matches + matching fingerprint count)
  5. Run all-pairs similarity matrix & flag submissions above threshold $\tau$
  6. Remove / delete a submission cleanly from the hash index & registry
  7. Run $(k, w)$ sensitivity / performance benchmark (naive $O(N \cdot w)$ scan vs. Monotonic Deque $O(N)$)
  8. Configure parameters ($k$, $w$, similarity threshold $\tau$) and exit cleanly (freeing all memory)
- [ ] **All 5 Mandatory Edge Cases** handled explicitly (see Section 5).

### Nice-to-Have (For Research Paper Bonus)
- [ ] Perturbation benchmark script/mode testing accuracy across variable renaming, comment injection, whitespace changes, and statement reordering under varying $(k, w)$ pairs.
- [ ] CSV export of benchmark timings and precision/recall results for PPT charts and Prof AK's paper write-up.

### Out of Scope (DO NOT Build)
- Any STL container (`std::vector`, `std::deque`, `std::unordered_map`, `std::map`, `std::set`, `std::string` as a core DS replacement — use `char[]` / raw structs).
- Full C++ compiler AST parser / lexer (stick to deterministic character/keyword scanning).
- GUI, web frontend, database, or network calls.

---

## 3. Core Data Structures & Contracts

All teammates code against these exact module boundaries (`src/normalizer.h`, `src/deque.h`, `src/hashtable.h`, `src/similarity.h`):

### A. `TokenStream` & `RollingHash` (`src/normalizer.h`)
```c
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
```

### B. `MonotonicDeque` (`src/deque.h`) — Array-Backed Circular Buffer
Stores `(hash_value, index)` pairs in non-decreasing hash order over the current sliding window of size $w$:
```c
#define DEQUE_CAP 4096

typedef struct {
    unsigned long long hash_val;
    int index;
} DequeItem;

typedef struct {
    DequeItem data[DEQUE_CAP];
    int front;
    int rear;
    int size;
    int capacity;
} MonotonicDeque;
```
- **Operations & Complexities:**
  - `deque_init(d, cap)` — $O(1)$
  - `deque_is_empty(d)` / `deque_is_full(d)` — $O(1)$
  - `deque_push_back_monotonic(d, val, idx)` — pops larger elements from back, inserts at rear: **$O(1)$ amortized**
  - `deque_pop_front_expired(d, min_idx)` — drops out-of-window front items: **$O(1)$**
  - `deque_front(d)` — returns window minimum: **$O(1)$**
  - `winnow_extract(hashes, n, w, out_fp, out_pos, &out_count)` — total **$O(n)$**

### C. `HashTable` (`src/hashtable.h`) — Separate Chaining
Maps `fingerprint_hash -> list of (submission_id, position)` occurrences:
```c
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
```
- **Operations & Complexities:**
  - `ht_init(ht)` — $O(B)$
  - `ht_insert(ht, fp_hash, sub_id, pos)` — **$O(1)$ average**, $O(N)$ worst-case
  - `ht_search(ht, fp_hash)` — **$O(1)$ average**, $O(N)$ worst-case
  - `ht_remove_submission(ht, sub_id)` — removes all occurrence nodes for `sub_id` and prunes empty `HashEntry` nodes (prevents memory leaks)
  - `ht_free_all(ht)` — frees every `OccurNode` and `HashEntry` cleanly before exit

---

## 4. Similarity Metric
For two submissions $A$ and $B$, let $F(A)$ and $F(B)$ be their **deduplicated sets** of selected Winnowing fingerprints:
- **Containment / Jaccard Similarity:**
  $$\text{Jaccard}(A, B) = \frac{|F(A) \cap F(B)|}{|F(A) \cup F(B)|} \times 100\%$$
- Computed directly from the **Hash Table** by querying each **unique** fingerprint of $A$ in $O(1)$ average time and counting each matching `sub_id` at most once per unique fingerprint (even if `ht_insert` recorded multiple positions `(sub_id, pos)` for repeated code blocks). This guarantees $\text{Jaccard}(A, B) \in [0\%, 100\%]$.

---

## 5. Mandatory Edge Cases Matrix

| Edge Case | Where It Occurs | Required Program Behavior |
|---|---|---|
| **Empty** | Empty `.c`/`.cpp` file, 0 registered submissions, empty deque/hash table on check/delete/list | Reject empty file cleanly; print clear `"Corpus is empty"` message without crashing |
| **Full** | Submissions $> \text{MAX\_SUBMISSIONS}$, tokens $> \text{MAX\_TOKENS}$, or deque reaches `DEQUE_CAP` | Graceful capacity warning + safe truncation/rejection (never buffer overflow) |
| **Not Found** | Missing file path, unknown `submission_id` on inspect/check/delete, fingerprint not in hash table | Return error status & print `"Submission / ID not found"` |
| **Duplicate** | Registering same submission ID or exact duplicate file/name already in corpus | Reject duplicate ID/name cleanly with prompt to remove or rename |
| **Invalid Input** | Non-numeric menu choice, $k \le 0$, $w \le 0$, $k > \text{token\_len}$, $w > \text{hash\_count}$, $\tau \notin [0, 100]$ | Clear `stdin` buffer, validate ranges, re-prompt cleanly without infinite loops |

---

## 6. Research Paper Bonus Plan (Empirical Benchmark)
Built-in Benchmark Mode (Menu Option 7) measures and prints:
1. **Runtime comparison:** Naive nested-loop window minimum $O(N \cdot w)$ vs. Monotonic Deque Winnowing $O(N)$ across token lengths $N \in \{500, 2000, 5000, 8000\}$ and $w \in \{4, 8, 16\}$.
2. **Perturbation robustness:** Similarity score retention across 4 realistic student edits (comment removal, whitespace/formatting change, identifier renaming, dead-code insertion) across $(k, w)$ settings.
3. **Hash Table health:** Load factor $\alpha$, collision count, and max chain length across bucket sizes.

---

## 7. Team Ownership Split & Viva Mastery Plan

> **PDF Rule:** Every member must commit to GitHub and explain **every line** of the codebase in the viva. Keep every module tight and hold a team cross-walkthrough before the second-last lab.

### 3-Member Ownership Split
1. **Ayush Aditya (`1DS25AI017`) — Input, Normalizer, Rolling Hash & Menu CLI (`src/normalizer.h/.c`, `src/main.c`, `samples/`):**
   - File loading, comment/whitespace stripping, deterministic token mapping, rolling polynomial $k$-gram hashing, 8-option menu CLI, and `empty`/`not found`/`invalid input` validation.
2. **Devesh Jajodia (`1DS25AI029`) — Custom `MonotonicDeque`, Winnowing Engine & Benchmarks (`src/deque.h/.c`, `tests/test_ds.c`, `tests/run_benchmark.c`):**
   - Circular array-backed `MonotonicDeque`, $O(n)$ Winnowing minimum selection, `isEmpty`/`isFull` guards, naive $O(n \cdot w)$ baseline & $(k, w)$ perturbation benchmarks.
3. **Ayush Kumar Rai (`1DS25AI019`) — Custom Chained `HashTable`, Similarity Scorer & Edge-Case Suite (`src/hashtable.h/.c`, `src/similarity.h/.c`, `tests/test_similarity.c`, `tests/test_edge_cases.c`):**
   - Separate-chaining `HashTable` (`insert`, `search`, `remove_submission`, `free_all`), deduplicated Jaccard similarity scorer, collision/load stats, and `duplicate`/`full` verification.
