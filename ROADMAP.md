# ROADMAP: CodeGuard — 1BAI303 Capstone AAT

> **Source of Truth:** [SPEC.md](SPEC.md) · **Selection Debate:** [debate.md](debate.md)  
> **Target Deadline:** Second-last lab session of III Semester (GitHub repo pushed **before** lab starts)

---

## Current Status
- **Active Phase:** **Phase 5 — Deliverables, Git Hygiene & Team Viva Prep** *(Phase 4 `-O2` benchmarks & perturbation tables verified and saved in `docs/` + `README.md`; team updated to 3 members)*
- **Chosen Topic:** Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)
- **Backup Topic:** Indexed Hostel Maintenance Complaint Triage (only if needed)

---

## Phase 0: Topic Registration & Skeleton Setup
- [x] Register group (`Ayush Aditya — 1DS25AI017`, `Devesh Jajodia — 1DS25AI029`, `Ayush Kumar Rai — 1DS25AI019`) and lock the topic (**"CodeGuard: Lab-Submission Plagiarism Checker using Monotonic Deque & Chained Hash Table"**) with Prof AK *(first-come, first-served! Confirm updated 3-member roster with the instructor)*.
- [x] Initialize GitHub repository (make clean incremental commits at each milestone rather than one giant final push).
- [x] Create directory layout (`src/`, `tests/`, `samples/`, `docs/`) and header contracts (`normalizer.h`, `deque.h`, `hashtable.h`, `similarity.h`).
- [x] Verify local C/C++ compiler (`gcc` / `g++`) setup for Phase 0 completion *(full binary compile command verified once `src/main.c` is added in Phase 2)*.
- **Verify:** `gcc -std=c11 -Wall -Wextra -Werror src/main.c src/normalizer.c src/deque.c src/hashtable.c src/similarity.c -o codeguard.exe`

---

## Phase 1: Core Data Structures (No-STL Implementation + Unit Tests)
> Build and unit-test each core structure sequentially so debugging stays fast for one person.

- [x] **Step 1 (`deque.c`):** Implement `MonotonicDeque` (`init`, `push_back_monotonic`, `pop_front_expired`, `front`, `isEmpty`, `isFull`) + `winnow_extract`.
- [x] **Step 2 (`hashtable.c`):** Implement `HashTable` with separate chaining (`init`, `insert`, `search`, `remove_submission`, `free_all`, collision stats).
- [x] **Step 3 (`normalizer.c`):** Implement `load_and_normalize_file`, deterministic C/C++ token normalizer (comments/whitespace/identifiers), and rolling $k$-gram hash generator.
- [x] **Step 4 (`tests/test_ds.c`):** Write standalone unit tests verifying:
  - Deque window-min correctness against a brute-force check on 50 random arrays.
  - Hash table insert/search/collision/delete + zero memory leaks (`valgrind` or ASan `-fsanitize=address`).
- **Depends on:** Phase 0
- **Verify (Run locally to confirm):** `gcc -std=c11 -Wall -Wextra -Werror tests/test_ds.c src/deque.c src/hashtable.c src/normalizer.c -o test_ds.exe && .\test_ds.exe`

---

## Phase 2: End-to-End Pipeline & Menu-Driven CLI
- [x] Implement `src/similarity.c` + `tests/test_similarity.c` with per-submission unique-fingerprint deduplication (so repeated `fp_hash` positions never push Jaccard $> 100\%$).
- [x] Connect Normalizer → Rolling Hash → Monotonic Deque → Chained Hash Table → Jaccard Similarity Scorer in `src/main.c`.
- [x] Implement all 8 menu options in `src/main.c`:
  1. Register submission (file or inline paste)
  2. List submissions
  3. Inspect submission tokens, hashes, and selected fingerprints (great for live demo!)
  4. Compare 1 submission vs. corpus
  5. All-pairs similarity matrix
  6. Remove submission (verifying hash table cleanup)
  7. Benchmark & Perturbation Mode
  8. Configure $(k, w, \tau)$ & Exit cleanly
- [x] Create realistic `.c`/`.cpp` demo samples in `samples/`:
  - `s1_original.c` (reference solution)
  - `s2_renamed.c` (same logic, renamed variables & edited comments — should flag high similarity)
  - `s3_formatted.c` (re-indented + extra blank lines — should flag high similarity)
  - `s4_independent.c` (different algorithm — should flag low similarity)
- **Depends on:** Phase 1
- **Verify (Run locally to confirm):**
  - `gcc -std=c11 -Wall -Wextra -Werror tests/test_e2e.c src/normalizer.c src/deque.c src/hashtable.c src/similarity.c -o test_e2e.exe && .\test_e2e.exe`
  - `gcc -std=c11 -Wall -Wextra -Werror src/main.c src/normalizer.c src/deque.c src/hashtable.c src/similarity.c -o codeguard.exe && .\codeguard.exe`

---

## Phase 3: Mandatory Edge Cases & Adversarial Testing
- [x] Test and verify all 5 required edge cases from `SPEC.md`:
  - `empty`: empty `.c` file, empty corpus operations (list/check/remove)
  - `full`: exceeding `MAX_SUBMISSIONS` (128), `MAX_TOKENS` (8191), or `DEQUE_CAP` (4096)
  - `not found`: invalid file path, non-existent submission ID
  - `duplicate`: duplicate submission ID or filename
  - `invalid input`: non-numeric menu input, $k \le 0$, $w \le 0$, $k > \text{tokens}$, $\tau$ out of $[0, 100]$
- [x] Verify memory safety across full 128-submission insert/remove cycles and all CLI edge cases (`tests/test_edge_cases.c` + `tests/run_edge_cases.ps1`). *(Note: WinLibs MinGW-w64 here does not bundle `-lasan`/`-lubsan`, so bounds/node-cleanup assertions were verified directly in C tests and end-to-end CLI runs.)*
- **Depends on:** Phase 2
- **Verify:** `powershell -ExecutionPolicy Bypass -File tests/run_edge_cases.ps1` passes all C suites and CLI scenarios with zero warnings/crashes.

---

## Phase 4: Benchmark Experiments (Optional Stretch / Research Paper Bonus)
> Complete Phases 0–3 first to guarantee a solid 10/10 submission. Run Option 7 timing first; expand to perturbation benchmarks if time permits for Prof AK's research paper bonus.

- [x] Run `-O2` benchmark (`tests/run_benchmark.c`) across $N \in \{500, 2000, 5000, 8000\}$ and $w \in \{4, 8, 16, 64, 256\}$:
  - Recorded Monotonic Deque $O(N)$ vs. Naive $O(N \cdot w)$ runtime speedup (up to `16.57x` at $N=2000, w=256$ and `15.30x` at $N=8000, w=256$).
  - Recorded similarity retention under variable renaming (`100.00%`), whitespace reformatting (`100.00%`), dead-code insertion (`82.05%`), and unrelated code (`12.90%`) across $(k, w)$ combinations.
  - Recorded hash table load factor (`0.9680`) and max chain length (`6`) up to `128` submissions.
- [x] Save measured tables and real sample run into `docs/BENCHMARK_REPORT.md` and `docs/SAMPLE_RUN.txt`, and reference them in `README.md`.
- **Depends on:** Phase 3
- **Verify:** Reproducible benchmark output table saved and referenced in `README.md`.

---

## Phase 5: Deliverables, Git Hygiene & Team Viva Prep
- [x] Verify Git history shows clean, step-by-step commits across Phases 0–4 (core DS, CLI, tests, docs).
- [ ] Ensure **all 3 members** (`Ayush Aditya`, `Devesh Jajodia`, `Ayush Kumar Rai`) are added as GitHub collaborators and push commits from their own accounts (e.g., PPT slides, sample/test additions, viva review fixes) for the multi-member commit history check.
- [ ] Finalize [README.md](README.md) (team names/USNs/roles & real benchmark output added; add final PPT/demo screenshots if desired).
- [ ] Finalize [AI_LOG.md](AI_LOG.md) documenting tools used, key prompts, and bugs/changes fixed by the team.
- [ ] Build 6–8 slide PPT covering:
  1. Problem & real-life motivation
  2. Why Monotonic Deque + Chained Hash Table (and why not naive/BST)
  3. Data structure diagrams (Circular Deque + Chained Hash Table)
  4. Operations & Time/Space Complexity table
  5. Live demo screenshots + edge-case handling
  6. Benchmark results (Paper-bonus angle)
  7. What AI assisted with vs. what the team designed, debugged & verified
- [ ] Conduct a 20-minute **team mock viva**: all 3 members trace *every line* of `deque.c`, `hashtable.c`, `normalizer.c`, `similarity.c`, and `main.c` aloud without looking at notes.
- [ ] Push final commits to GitHub **before** the second-last lab session begins.
- **Depends on:** Phase 4
- **Verify:** Clean `git clone` into a fresh folder compiles and runs the demo flawlessly on lab machines.
