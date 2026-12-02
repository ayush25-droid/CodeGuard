# ROADMAP: CodeGuard — 1BAI303 Capstone AAT

> **Source of Truth:** [SPEC.md](SPEC.md) · **Selection Debate:** [debate.md](debate.md)  
> **Target Deadline:** Second-last lab session of III Semester (GitHub repo pushed **before** lab starts)

---

## Current Status
- **Active Phase:** **Phase 0 — Registration & Repo Setup**
- **Chosen Topic:** Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)
- **Backup Topic:** Indexed Hostel Maintenance Complaint Triage (only if needed)

---

## Phase 0: Topic Registration & Skeleton Setup
- [ ] Register as a **solo student** (Name, USN) and lock the topic (**"CodeGuard: Lab-Submission Plagiarism Checker using Monotonic Deque & Chained Hash Table"**) with Prof AK *(first-come, first-served! Confirm solo approval with the instructor)*.
- [ ] Initialize GitHub repository (make clean incremental commits at each milestone rather than one giant final push).
- [ ] Create directory layout (`src/`, `tests/`, `samples/`, `docs/`) and header contracts (`normalizer.h`, `deque.h`, `hashtable.h`, `similarity.h`).
- [ ] Verify local C/C++ compiler (`gcc` / `g++`) builds an empty `main.c` cleanly with `-Wall -Wextra -Werror`.
- **Verify:** `gcc -std=c11 -Wall -Wextra src/main.c -o codeguard` compiles with zero warnings.

---

## Phase 1: Core Data Structures (No-STL Implementation + Unit Tests)
> Build and unit-test each core structure sequentially so debugging stays fast for one person.

- [ ] **Step 1 (`deque.c`):** Implement `MonotonicDeque` (`init`, `push_back_monotonic`, `pop_front_expired`, `front`, `isEmpty`, `isFull`) + `winnow_extract`.
- [ ] **Step 2 (`hashtable.c`):** Implement `HashTable` with separate chaining (`init`, `insert`, `search`, `remove_submission`, `free_all`, collision stats).
- [ ] **Step 3 (`normalizer.c`):** Implement `load_file`, deterministic C/C++ token normalizer (comments/whitespace/identifiers), and rolling $k$-gram hash generator.
- [ ] **Step 4 (`tests/test_ds.c`):** Write standalone unit tests verifying:
  - Deque window-min correctness against a brute-force check on 50 random arrays.
  - Hash table insert/search/collision/delete + zero memory leaks (`valgrind` or ASan `-fsanitize=address`).
- **Depends on:** Phase 0
- **Verify:** `gcc -std=c11 -Wall -Wextra -fsanitize=address tests/test_ds.c src/deque.c src/hashtable.c src/normalizer.c -o test_ds && ./test_ds` passes all assertions with 0 sanitizer errors.

---

## Phase 2: End-to-End Pipeline & Menu-Driven CLI
- [ ] Connect Normalizer → Rolling Hash → Monotonic Deque → Chained Hash Table → Jaccard Similarity Scorer.
- [ ] Implement all 8 menu options in `src/main.c`:
  1. Register submission (file or inline paste)
  2. List submissions
  3. Inspect submission tokens, hashes, and selected fingerprints (great for live demo!)
  4. Compare 1 submission vs. corpus
  5. All-pairs similarity matrix
  6. Remove submission (verifying hash table cleanup)
  7. Benchmark & Perturbation Mode
  8. Configure $(k, w, \tau)$ & Exit cleanly
- [ ] Create realistic `.c`/`.cpp` demo samples in `samples/`:
  - `s1_original.c` (reference solution)
  - `s2_renamed.c` (same logic, renamed variables & edited comments — should flag high similarity)
  - `s3_formatted.c` (re-indented + extra blank lines — should flag high similarity)
  - `s4_independent.c` (different algorithm — should flag low similarity)
- **Depends on:** Phase 1
- **Verify:** Run live CLI demo on `samples/` and verify `s1` vs `s2` > 70% similarity while `s1` vs `s4` < 25%.

---

## Phase 3: Mandatory Edge Cases & Adversarial Testing
- [ ] Test and verify all 5 required edge cases from `SPEC.md`:
  - `empty`: empty `.c` file, empty corpus operations (list/check/remove)
  - `full`: exceeding `MAX_SUBMISSIONS`, `MAX_TOKENS`, or `DEQUE_CAP`
  - `not found`: invalid file path, non-existent submission ID
  - `duplicate`: duplicate submission ID or filename
  - `invalid input`: non-numeric menu input, $k \le 0$, $w \le 0$, $k > \text{tokens}$, $\tau$ out of $[0, 100]$
- [ ] Run full ASan (`-fsanitize=address,undefined`) session exercising every menu option and edge case, confirming clean exit with 0 leaks.
- **Depends on:** Phase 2
- **Verify:** `tests/run_edge_cases.sh` (or `.ps1`) passes all edge-case checks with zero crashes and zero memory leaks.

---

## Phase 4: Benchmark Experiments (Optional Stretch / Research Paper Bonus)
> Complete Phases 0–3 first to guarantee a solid 10/10 submission. Run Option 7 timing first; expand to perturbation benchmarks if time permits for Prof AK's research paper bonus.

- [ ] Run Option 7 benchmark across $N \in \{500, 2000, 5000, 8000\}$ and $w \in \{4, 8, 16\}$:
  - Record Monotonic Deque $O(N)$ vs. Naive $O(N \cdot w)$ runtime speedup.
  - *(Optional paper bonus)* Record similarity retention under variable renaming, comment stripping, and dead-code insertion across $(k, w)$ combinations.
  - Record hash table load factor and max chain length.
- [ ] Save measured tables and sample screenshots into `docs/` for `README.md` and the PPT.
- **Depends on:** Phase 3
- **Verify:** Reproducible benchmark output table saved and referenced in `README.md`.

---

## Phase 5: Deliverables, Git Hygiene & Solo Viva Prep
- [ ] Verify Git history shows clean, step-by-step commits across Phases 0–4 (core DS, CLI, tests, docs).
- [ ] Finalize [README.md](README.md) with real sample output, measured benchmark numbers, and your Name/USN.
- [ ] Finalize [AI_LOG.md](AI_LOG.md) documenting tools used, key prompts, and bugs/changes fixed by yourself.
- [ ] Build 6–8 slide PPT covering:
  1. Problem & real-life motivation
  2. Why Monotonic Deque + Chained Hash Table (and why not naive/BST)
  3. Data structure diagrams (Circular Deque + Chained Hash Table)
  4. Operations & Time/Space Complexity table
  5. Live demo screenshots + edge-case handling
  6. Benchmark results (Paper-bonus angle)
  7. What AI assisted with vs. what you designed, debugged & verified yourself
- [ ] Conduct a 15-minute **solo mock viva**: trace *every line* of `deque.c`, `hashtable.c`, `normalizer.c`, and `main.c` aloud without looking at notes.
- [ ] Push final commits to GitHub **before** the second-last lab session begins.
- **Depends on:** Phase 4
- **Verify:** Clean `git clone` into a fresh folder compiles and runs the demo flawlessly on lab machines.
