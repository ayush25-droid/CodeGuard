# CodeGuard — Lab-Submission Plagiarism & Structural Similarity Checker

> **1BAI303 · Data Structures and Applications · III Semester (2026–27) · Capstone AAT**  
> Menu-driven C/C++ application built **without STL containers** using a **Custom Array-Backed Monotonic Deque (Winnowing)** and a **Custom Chained Hash Table**.

---

## 1. The Problem

In programming labs, students frequently submit copied `.c` or `.cpp` code disguised by renaming variables, altering whitespace/indentation, or adding/removing comments.

- **Exact string / file hashing** fails completely if even one identifier or space changes.
- **Brute-force substring comparison** across all submission pairs scales poorly ($O(M^2 \cdot N^2)$) and breaks on minor formatting edits.

**CodeGuard** solves this offline in C/C++ using the **Winnowing** algorithm:
1. Normalize code into a deterministic token stream (stripping comments/whitespace and collapsing identifier names).
2. Compute rolling polynomial $k$-gram hashes.
3. Extract guaranteed document fingerprints in **$O(N)$** time using a **Monotonic Deque** over a sliding window of width $w$.
4. Index and match fingerprints across all submissions in **$O(1)$ average** time using a **Separate-Chaining Hash Table**.

---

## 2. Why These Data Structures (and Why Not Another)?

| Question | Why Our Choice Works | Why Alternatives Fall Short |
|---|---|---|
| **Why a Monotonic Deque for Winnowing?** | Maintains window minimums in **amortized $O(1)$ per step** ($O(N)$ total) by discarding dominated hashes from the rear and expired indices from the front. | **Naive nested loop** takes $O(N \cdot w)$ per file; **Min-Heap** takes $O(N \log w)$ and needs lazy deletion for expired indices; **Plain Queue** cannot pop larger elements from the rear in $O(1)$. |
| **Why a Custom Chained Hash Table for Indexing?** | Maps 64-bit fingerprint hashes directly to occurrence lists (`sub_id, pos`) in **$O(1)$ average** lookup, making corpus-wide matching instant. | **Sorted Array / BST** costs $O(\log F)$ per lookup and suffers from skew or complex 2-child pointer deletion when removing a submission; **Open Addressing** complicates deletion with tombstones. |
| **Why Array-Backed Deque + Chained Table Together?** | The Deque reduces a file of $N$ hashes to a compact set of fingerprints; the Hash Table matches those fingerprints across the whole class without scanning every pair of raw files. | Neither structure solves the problem well alone: a Deque alone still requires $O(M^2 \cdot |F|)$ pairwise comparison, and a Hash Table alone on *all* $k$-grams blows up memory by a factor of $w$. |

---

## 3. Operations & Time / Space Complexity

Let $N$ = normalized token count of a file, $k$ = $k$-gram length, $w$ = Winnowing window size, $F$ = total unique fingerprints in corpus, $B$ = hash table bucket count (`4099`).

| Component | Operation | Time Complexity | Space Complexity |
|---|---|---|---|
| **Normalizer** | `load_and_normalize_file` + `compute_rolling_hashes` | $O(N)$ | $O(N)$ |
| **Monotonic Deque** | `deque_push_back_monotonic` | $O(1)$ amortized | $O(w)$ |
| **Monotonic Deque** | `deque_pop_front_expired` | $O(1)$ | $O(1)$ |
| **Monotonic Deque** | `deque_front` | $O(1)$ | $O(1)$ |
| **Winnowing** | `winnow_extract(hashes, n, w)` | $O(N)$ | $O(w)$ aux, $O(N/w)$ fingerprints |
| **Hash Table** | `ht_insert(fp_hash, sub_id, pos)` | $O(1)$ avg / $O(F)$ worst | $O(1)$ per node |
| **Hash Table** | `ht_search(fp_hash)` | $O(1)$ avg / $O(F)$ worst | $O(1)$ |
| **Hash Table** | `ht_remove_submission(sub_id)` | $O(F)$ worst (corpus cleanup) | Frees nodes |
| **Similarity** | `compare_against_corpus(sub_id)` | $O(|F_A| \cdot \text{avg\_matches})$ | $O(M)$ match array |

---

## 4. Edge Cases Handled

- **Empty:** Rejects empty `.c`/`.cpp` files; gracefully reports empty corpus on list/check/remove.
- **Full:** Bounds checks on `MAX_SUBMISSIONS`, `MAX_TOKENS`, and `DEQUE_CAP` prevent buffer overflows.
- **Not Found:** Validates file paths, submission IDs, and missing fingerprint lookups with clear error messages.
- **Duplicate:** Rejects duplicate submission IDs or already-registered submission filenames.
- **Invalid Input:** Guards against non-numeric menu entries, $k \le 0$, $w \le 0$, $k > \text{tokens}$, and threshold $\tau \notin [0, 100]$.

---

## 5. Build & Run

```bash
# Compile (pure C11, zero external libraries or STL containers)
gcc -O2 -std=c11 -Wall -Wextra -Werror src/main.c src/normalizer.c src/deque.c src/hashtable.c src/similarity.c -o codeguard.exe

# Run interactive menu-driven program
.\codeguard.exe

# Run all unit tests + CLI edge-case suite
powershell -ExecutionPolicy Bypass -File tests/run_edge_cases.ps1

# Run O(N) vs O(N*w) & (k, w) perturbation benchmark
gcc -O2 -std=c11 -Wall -Wextra -Werror tests/run_benchmark.c src/deque.c src/hashtable.c src/normalizer.c src/similarity.c -o run_benchmark.exe
.\run_benchmark.exe
```

### Sample Run *(Actual Output — Full Log in [docs/SAMPLE_RUN.txt](docs/SAMPLE_RUN.txt))*
```text
=== CodeGuard: Winnowing Plagiarism Checker (k=5, w=4, tau=60.0%) ===
> Choice: 2
ID     Name                         Tokens   Hashes   Fingerprints
-------------------------------------------------------------------
1      s1_original.c                224      220      86
2      s2_renamed.c                 224      220      86
3      s3_formatted.c               224      220      86
4      s4_independent.c             230      226      83
HashTable -> unique_keys=124, total_occurrences=341, max_chain=2, load=0.0303

> Choice: 4
Enter Submission ID to check: 1
Matches for ID 1 (s1_original.c) [threshold=60.0%]:
  -> ID 2    (s2_renamed.c            ): 100.00% (69 shared FPs) [FLAGGED]
  -> ID 3    (s3_formatted.c          ): 100.00% (69 shared FPs) [FLAGGED]
  -> ID 4    (s4_independent.c        ):  12.90% (16 shared FPs) [CLEAN]
```

### Measured Benchmarks *(Full Tables in [docs/BENCHMARK_REPORT.md](docs/BENCHMARK_REPORT.md))*
- **Runtime Scaling (`-O2`, $N=8000$, 400 reps):** Monotonic Deque stays invariant at **`68–99 ms`** across $w \in [4, 256]$, whereas Naive scan grows from `27 ms` ($w=4$) to **`1438 ms`** ($w=256$) — **`15.30x` speedup** (up to **`16.57x`** at $N=2000, w=256$).
- **$(k, w)$ Perturbation Robustness (vs. `s1_original.c`):** Default `(5, 4)` achieves **`100.00%`** on renamed/reformatted copies, **`82.05%`** under dead-code insertion, and only **`12.90%`** on unrelated code (`s4_independent.c`).
- **Hash Table Health (`HT_BUCKETS = 4099`):** At full capacity (`128` submissions, `10,912` occurrences, `3,968` unique keys), load factor is `0.9680` and `max_chain_len` is `6`.

---

## 6. Repository Layout

```text
.
├── src/
│   ├── main.c           # Menu-driven CLI & input validation
│   ├── normalizer.h/c   # Comment/whitespace stripper & rolling k-gram hasher
│   ├── deque.h/c        # Custom array-backed Monotonic Deque & Winnowing
│   ├── hashtable.h/c    # Custom separate-chaining Hash Table
│   └── similarity.h/c   # Deduplicated Jaccard scoring
├── samples/             # Sample .c submissions (original, renamed, formatted, independent)
├── tests/               # test_ds.c, test_similarity.c, test_e2e.c, test_edge_cases.c, run_benchmark.c, run_edge_cases.ps1
├── docs/                # BENCHMARK_REPORT.md, SAMPLE_RUN.txt, PPT_SLIDES.md, VIVA_PREP.md
├── SPEC.md              # Architecture, contracts & scope
├── ROADMAP.md           # Phased milestones & verification commands
├── AI_LOG.md            # Mandatory AI usage & human verification log
└── README.md            # Project overview & viva reference
```

---

## 7. Team Members & Roles

| Name | USN | Module Ownership (Viva & GitHub) |
|---|---|---|
| `Ayush Aditya` | `1DS25AI017` | Token Normalizer, Rolling $k$-Gram Hasher, Menu-Driven CLI & Demo Samples (`src/normalizer.h/.c`, `src/main.c`, `samples/`) |
| `Devesh Jajodia` | `1DS25AI029` | Custom Array-Backed Monotonic Deque, Winnowing Engine & Benchmarks (`src/deque.h/.c`, `tests/test_ds.c`, `tests/run_benchmark.c`) |
| `Ayush Kumar Rai` | `1DS25AI019` | Custom Separate-Chaining Hash Table, Deduplicated Similarity Scorer & Edge-Case Suite (`src/hashtable.h/.c`, `src/similarity.h/.c`, `tests/test_similarity.c`, `tests/test_edge_cases.c`) |
