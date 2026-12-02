# CodeGuard — Capstone AAT Presentation (8 Slides)

> **Course:** 1BAI303 · Data Structures and Applications · III Semester (2026–27)  
> **Team:** Ayush Aditya (`1DS25AI017`) · Devesh Jajodia (`1DS25AI029`) · Ayush Kumar Rai (`1DS25AI019`)  
> **Repo:** `https://github.com/ayush25-droid/CodeGuard`

---

## Slide 1 — Title & Problem Statement
- **Title:** CodeGuard — Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)
- **Team:** Ayush Aditya (`1DS25AI017`) · Devesh Jajodia (`1DS25AI029`) · Ayush Kumar Rai (`1DS25AI019`)
- **Real-Life Problem:**
  - Lab instructors receive dozens of `.c`/`.cpp` submissions for the same assignment.
  - Copied code is routinely disguised by **renaming variables**, **editing comments**, or **reformatting whitespace**.
  - Exact file hashing fails on 1 changed character; brute-force substring matching costs $O(M^2 \cdot N^2)$.
- **Our Solution (Pure C11, Zero STL):**
  - Offline, menu-driven C11 CLI combining a **Custom Array-Backed Monotonic Deque** (Winnowing) and a **Custom Separate-Chaining Hash Table**.

---

## Slide 2 — Why Monotonic Deque + Chained Hash Table?
- **Why Monotonic Deque for Sliding-Window Fingerprints?**
  - Maintains the window minimum in **$O(1)$ amortized per step ($O(N)$ total)** by popping dominated larger/equal elements from the rear and expired out-of-window indices from the front.
  - Beats **Naive nested loop** $O(N \cdot w)$ (up to **16.57x** faster at $w=256$), **Min-Heap** $O(N \log w)$ (needs lazy deletion), and **Plain Queue** (cannot pop from rear).
- **Why Separate-Chaining Hash Table for Corpus Indexing?**
  - Maps 64-bit fingerprint hashes $\rightarrow$ `(sub_id, pos)` occurrence chains in **$O(1)$ average time**.
  - Beats **Sorted Array / BST** ($O(\log F)$ + skew/2-child deletion complexity) and **Open Addressing** (tombstone clutter on submission removal).
- **Why Both Together?**
  - Deque shrinks $N$ hashes to $\approx N/w$ guaranteed fingerprints; Hash Table matches fingerprints corpus-wide without $O(M^2 \cdot N)$ pairwise file scans.

---

## Slide 3 — Data Structure Architecture & Diagrams

```text
Source (.c/.cpp) ──► Deterministic Normalizer ──► Rolling k-Gram Hashes [0..N-k]
                                                            │
                                                            ▼
┌─────────────────────────────────────────────────────────────────────────┐
│ 1. Custom Array-Backed Monotonic Deque (DEQUE_CAP = 4096)               │
│    front -> [ (hash=0x28ed, idx=9) | (hash=0x4c83, idx=10) ] <- rear    │
│    Invariant: non-decreasing hash_val; rightmost tie-break (>= pop)     │
└───────────────────────────────────┬─────────────────────────────────────┘
                                    │ Emits unique window minimums (Winnowing)
                                    ▼
┌─────────────────────────────────────────────────────────────────────────┐
│ 2. Custom Chained Hash Table (HT_BUCKETS = 4099)                        │
│    buckets[h % 4099] ─► HashEntry(fp_hash) ─► OccurNode(sub_id, pos)    │
│                                                  └─► OccurNode(...)     │
└───────────────────────────────────┬─────────────────────────────────────┘
                                    │ Deduplicated Jaccard |A ∩ B| / |A ∪ B|
                                    ▼
                         Ranked Similarity Report
```

---

## Slide 4 — Core Operations & Complexity Analysis

| Module | Operation | Time | Space |
|---|---|---|---|
| `normalizer.c` | `load_and_normalize_file` + `compute_rolling_hashes` | $O(N)$ | $O(N)$ |
| `deque.c` | `deque_push_back_monotonic` | $O(1)$ amortized | $O(w)$ |
| `deque.c` | `deque_pop_front_expired` / `deque_front` | $O(1)$ | $O(1)$ |
| `deque.c` | `winnow_extract` | **$O(N)$** | $O(w)$ aux |
| `hashtable.c` | `ht_insert` / `ht_search` | **$O(1)$ avg** / $O(F)$ worst | $O(1)$ / node |
| `hashtable.c` | `ht_remove_submission` | $O(F)$ worst (prunes empty keys) | Frees nodes |
| `similarity.c` | `compare_against_corpus` | $O(|F_A| \cdot \text{avg\_matches})$ | $O(M)$ |

---

## Slide 5 — Live Demo Output & Edge Cases Handled
- **Real CLI Demo (`k=5, w=4, tau=60%`):**
  - `s1_original.c` (224 tokens $\rightarrow$ 86 FPs) vs. `s2_renamed.c` (**100.00%**, 69 shared FPs) **[FLAGGED]**
  - `s1_original.c` vs. `s3_formatted.c` (**100.00%**, 69 shared FPs) **[FLAGGED]**
  - `s1_original.c` vs. `s4_independent.c` (**12.90%**, 16 shared FPs) **[CLEAN]**
- **All 5 Mandatory Edge Cases Tested (`tests/run_edge_cases.ps1`):**
  - **Empty:** 0-byte file, comment-only paste, empty corpus queries.
  - **Full:** `MAX_TOKENS` (`8191`) safe truncation, `DEQUE_CAP` (`4096`), `MAX_SUBMISSIONS` (`128`) rejection on `#129`.
  - **Not Found:** Missing file path & unknown `sub_id` across Inspect/Compare/Remove.
  - **Duplicate:** Duplicate `sub_id`, duplicate filename, duplicate `(fp_hash, sub_id, pos)`.
  - **Invalid Input:** Non-numeric menu entries, $k \le 0$, $w \le 0$, $w > \text{DEQUE\_CAP}$, $\tau \notin [0, 100]$.

---

## Slide 6 — Benchmark Results (`-O2`, Paper-Bonus Angle)
1. **Runtime Scaling (`N=8000`, 400 reps):**
   - `MonotonicDeque` stays flat at **`68–99 ms`** across $w \in [4, 256]$ ($O(N)$ invariance).
   - `Naive` scales linearly from `27 ms` ($w=4$) to **`1438 ms`** ($w=256$) — **`15.30x` speedup** (peak **`16.57x`** at $N=2000, w=256$).
2. **$(k, w)$ Perturbation Robustness (vs. `s1_original.c`):**
   - `(3, 3)`: `88.00%` deadcode vs. `31.19%` unrelated (noisy short grams).
   - **`(5, 4)` (Default):** **`100.00%`** renamed/formatted, **`82.05%`** deadcode vs. **`12.90%`** unrelated (**`69.15%`** margin).
   - `(9, 6)`: `76.12%` deadcode vs. `5.31%` unrelated.
3. **Hash Table Health (`HT_BUCKETS = 4099`):** At 128 submissions (`10,912` occurrences, `3,968` unique keys), $\alpha = 0.9680$ and `max_chain_len = 6`.

---

## Slide 7 — Team Ownership & AI vs. Human Contributions
- **Team Roles:**
  - **Ayush Aditya (`1DS25AI017`):** Normalizer, Rolling Hash, Menu CLI & Samples (`normalizer.c`, `main.c`, `samples/`)
  - **Devesh Jajodia (`1DS25AI029`):** Monotonic Deque, Winnowing Engine & Benchmarks (`deque.c`, `test_ds.c`, `run_benchmark.c`)
  - **Ayush Kumar Rai (`1DS25AI019`):** Chained Hash Table, Similarity Scorer & Edge-Case Suite (`hashtable.c`, `similarity.c`, `test_edge_cases.c`)
- **What AI Assisted With:** Initial spec/roadmap structuring, module scaffolding, and unit-test generation.
- **What the Team Designed, Fixed & Verified:**
  - Enforced **zero-STL pure C11** structures (`MonotonicDeque` + `HashTable`).
  - Caught & fixed repeated-fingerprint Jaccard inflation (`>100%` risk) via unique-FP deduplication (`last_fp_seen`).
  - Fixed heap allocation for `Submission corpus[128]` (`~21 MB`, preventing Windows stack overflow) and `snprintf` safety under `-Werror`.
  - Ran brute-force random-array tests, 128-submission leak/cleanup tests, and `-O2` benchmarks.

---

## Slide 8 — Live Demo & Viva Checklist
1. Compile clean from repo root: `gcc -O2 -std=c11 -Wall -Wextra -Werror src/*.c -o codeguard.exe`
2. Load `samples/s1_original.c`, `s2_renamed.c`, `s3_formatted.c`, `s4_independent.c`
3. Show **Option 3** (live `MonotonicDeque` window trace)
4. Show **Option 4 / 5** (100% vs. 12.90% separation) & **Option 6** (clean `HashTable` node removal)
5. Show **Option 7** ($O(N)$ vs. $O(N \cdot w)$ live benchmark)
