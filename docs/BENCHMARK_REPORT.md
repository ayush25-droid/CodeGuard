# CodeGuard Benchmark Report (`-O2`, WinLibs GCC 16.2.0)

**Reproduce with:**
```powershell
gcc -O2 -std=c11 -Wall -Wextra -Werror tests/run_benchmark.c src/deque.c src/hashtable.c src/normalizer.c src/similarity.c -o run_benchmark.exe
.\run_benchmark.exe
```

---

## 1. Runtime Scaling: Monotonic Deque $O(N)$ vs. Naive Scan $O(N \cdot w)$

Measured total runtime across repeated runs (`Reps = 1000` for $N \le 2000$; `Reps = 400` for $N \ge 5000$):

| $N$ (hashes) | $w$ (window) | Reps | Fingerprints | Deque (ms) | Naive (ms) | Speedup (Naive / Deque) |
|---:|---:|---:|---:|---:|---:|---:|
| 500 | 4 | 1000 | 194 | 9.00 | 3.00 | 0.33x |
| 500 | 8 | 1000 | 114 | 8.00 | 7.00 | 0.88x |
| 500 | 16 | 1000 | 57 | 9.00 | 12.00 | **1.33x** |
| 500 | 64 | 1000 | 14 | 8.00 | 49.00 | **6.12x** |
| 500 | 256 | 1000 | 2 | 9.00 | 118.00 | **13.11x** |
| 2000 | 4 | 1000 | 799 | 38.00 | 13.00 | 0.34x |
| 2000 | 8 | 1000 | 436 | 43.00 | 30.00 | 0.70x |
| 2000 | 16 | 1000 | 225 | 43.00 | 59.00 | **1.37x** |
| 2000 | 64 | 1000 | 61 | 46.00 | 211.00 | **4.59x** |
| 2000 | 256 | 1000 | 15 | 47.00 | 779.00 | **16.57x** |
| 5000 | 4 | 400 | 1992 | 44.00 | 16.00 | 0.36x |
| 5000 | 8 | 400 | 1095 | 59.00 | 31.00 | 0.53x |
| 5000 | 16 | 400 | 560 | 56.00 | 58.00 | **1.04x** |
| 5000 | 64 | 400 | 151 | 60.00 | 222.00 | **3.70x** |
| 5000 | 256 | 400 | 44 | 60.00 | 858.00 | **14.30x** |
| 8000 | 4 | 400 | 3186 | 68.00 | 27.00 | 0.40x |
| 8000 | 8 | 400 | 1756 | 96.00 | 46.00 | 0.48x |
| 8000 | 16 | 400 | 907 | 97.00 | 87.00 | 0.90x |
| 8000 | 64 | 400 | 252 | 99.00 | 358.00 | **3.62x** |
| 8000 | 256 | 400 | 66 | 94.00 | 1438.00 | **15.30x** |

**Key Observation:** At `N = 8000`, `MonotonicDeque` stays nearly flat (`68–99 ms`) regardless of whether $w = 4$ or $w = 256$ (confirming $O(N)$ invariance to $w$), whereas Naive scanning scales linearly with $w$ (`27 ms` $\rightarrow$ `1438 ms`, up to **16.57x slower** at $N=2000, w=256$). For tiny windows ($w \le 8$), the tight array scan wins on raw constant-factor cache locality over circular modulo arithmetic.

---

## 2. $(k, w)$ Perturbation Robustness (Jaccard % vs. `samples/s1_original.c`)

| $(k, w)$ | `s2_renamed.c` (Renamed IDs + Comments) | `s3_formatted.c` (Whitespace / Braces) | `s1_deadcode` (Unused Vars + Extra Code) | `s4_independent.c` (Unrelated Algorithm) | Separation (`deadcode - indep`) |
|---|---:|---:|---:|---:|---:|
| `(3, 3)` | 100.00% | 100.00% | 88.00% | 31.19% | 56.81% |
| **`(5, 4)` (Default)** | **100.00%** | **100.00%** | **82.05%** | **12.90%** | **69.15%** |
| `(7, 5)` | 100.00% | 100.00% | 75.34% | 7.44% | 67.90% |
| `(9, 6)` | 100.00% | 100.00% | 76.12% | 5.31% | **70.81%** |

**Key Observation:** `(3, 3)` leaks too many accidental short-gram overlaps (`31.19%` on unrelated code), while `(5, 4)` hits a sweet spot: **100.00%** detection on variable renaming/reformatting, **82.05%** retention under dead-code injection, and only **12.90%** on unrelated code (**69.15%** margin).

---

## 3. Hash Table Health Across Corpus Sizes (`HT_BUCKETS = 4099`, $k=5, w=4$)

| Submissions | Unique Keys | Total Occurrences | Load Factor ($\alpha$) | Max Chain Length |
|---:|---:|---:|---:|---:|
| 4 | 124 | 341 | 0.0303 | 2 |
| 32 | 992 | 2728 | 0.2420 | 3 |
| 64 | 1984 | 5456 | 0.4840 | 4 |
| 128 | 3968 | 10912 | 0.9680 | 6 |

**Key Observation:** Even at maximum corpus capacity (`128` submissions, `10,912` occurrences), load factor stays below `1.0` (`0.9680`) and worst-case bucket chain length is only `6`, preserving $O(1)$ average lookup.
