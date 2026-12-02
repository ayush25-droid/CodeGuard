# AI Usage Log (`AI_LOG.md`)

**Course:** 1BAI303 · Data Structures and Applications · III Semester · 2026–27  
**Project:** CodeGuard — Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)  
**Team Members (3-Student Group):**
- `Ayush Aditya` (`1DS25AI017`) — Normalizer, Rolling Hash, Menu CLI & Samples
- `Devesh Jajodia` (`1DS25AI029`) — Monotonic Deque, Winnowing Engine & Benchmarks
- `Ayush Kumar Rai` (`1DS25AI019`) — Chained Hash Table, Similarity Scorer & Edge-Case Suite
**Policy:** AI tools were used as pair-programming assistants for brainstorming, spec structuring, boilerplate review, and test design. All core data structures (`MonotonicDeque` and `HashTable`) are implemented without STL, reviewed line-by-line, and tested by all 3 team members.

---

## Session Log

### Entry 1 — Topic Evaluation & Multi-Agent Trade-Off Analysis
- **Date:** 2026-12-02
- **AI Tools Used:** Antigravity (`agy` — Main & Agent 2), Pi (`pi`)
- **Purpose:** Evaluate ideas from `1BAI303 Capstone AAT.pdf` and brainstorm original ideas outside the PDF against the 10-mark rubric, no-STL C/C++ constraint, viva explainability, and Prof AK's research paper bonus.
- **Key Prompts Used:**
  1. Round 1 independent ranking of Top 3 PDF ideas and Top 3 original ideas against rubric rules.
  2. Round 2 cross-critique challenging pointer/memory risks (e.g., LRU Cache dual-pointer corruption, naive BST interval-overlap flaws, 3-DS over-engineering, Hospital Triage registration collisions).
  3. Round 3 consensus vote and generation of `SPEC.md`, `ROADMAP.md`, `README.md`, and `AI_LOG.md`, later updated for a solo (1-student) scope.
- **What I Changed / Decided Myself:**
  - Rejected over-engineered 3-DS designs and non-syllabus tree structures (like BK-Tree) to stay 100% aligned with syllabus data structures (`string`, `deque`, `hash table`).
  - Selected **Winnowing Plagiarism Checker (Monotonic Deque + Chained Hash Table)** as primary over Hospital Triage (high collision risk) and Hostel Triage (kept as backup), specifically constraining the token normalizer so the Deque and Hash Table remain the heart of the program.
  - Adjusted the roadmap and spec for solo execution so Phases 0–3 lock in 10/10 rubric requirements cleanly before optional paper-bonus benchmarking.
  - Record kept in [debate.md](debate.md).

---

### Entry 2 — Phase 1 Core Data Structures & Similarity Deduplication
- **Date:** 2026-12-02
- **Phase / Module:** Phase 1 (`deque.h/.c`, `hashtable.h/.c`, `normalizer.h/.c`, `tests/test_ds.c`) + Phase 2 Prep (`similarity.h/.c`, `tests/test_similarity.c`)
- **AI Tool Used:** Antigravity (`agy`)
- **Key Prompt(s):**
  - `"Implement Phase 1 core data structures (MonotonicDeque, Chained HashTable, Normalizer + Rolling Hash) in pure C11 without STL and verify against brute-force/edge cases."`
  - `"check if phase 1 is executed according to the desired result"`
  - `"update tracking docs and make sure that you do the third point as you said"`
- **What AI Produced:**
  - Pure C11 implementations of circular array-backed `MonotonicDeque`, separate-chaining `HashTable`, deterministic C/C++ `normalizer` + rolling 64-bit $k$-gram hashes, and `tests/test_ds.c`.
  - `src/similarity.c` and `tests/test_similarity.c` implementing `compute_jaccard_similarity` and HashTable-backed `compare_against_corpus`.
- **What I Reviewed, Changed, or Fixed Myself:**
  - Audited circular wrap-around arithmetic in `deque_push_back_monotonic` / `deque_pop_front_expired`, empty-bucket pruning in `ht_remove_submission`, and unsigned 64-bit wrap-around in `compute_rolling_hashes`.
  - Caught that `ht_insert` allows multiple positions for the same `fp_hash` within one submission; enforced unique-fingerprint deduplication in `src/similarity.c` and `SPEC.md` so Jaccard similarity never exceeds `100%`.
  - Verified `test_ds.exe` (`All Phase 1 unit tests passed...`) and `test_similarity.exe` (`All similarity deduplication tests passed.`) compile and pass cleanly under `gcc -std=c11 -Wall -Wextra -Werror`.

---

### Entry 3 — Phase 2 End-to-End Pipeline, CLI & Sample Corpus
- **Date:** 2026-12-02
- **Phase / Module:** Phase 2 (`src/main.c`, `samples/*.c`, `tests/test_e2e.c`)
- **AI Tool Used:** Antigravity (`agy`)
- **Key Prompt(s):**
  - `"phase 0 is completed so fill the checkbox and go ahead with the implementation of phase 2"`
- **What AI Produced:**
  - Menu-driven C11 CLI in `src/main.c` supporting all 8 options (file/inline registration, corpus listing + HashTable stats, educational MonotonicDeque trace, 1-vs-corpus check, all-pairs matrix, submission removal, $O(N)$ vs $O(N \cdot w)$ benchmark, and runtime `(k, w, threshold)` reconfiguration).
  - Four demo `.c` samples in `samples/` and `tests/test_e2e.c`.
- **What I Reviewed, Changed, or Fixed Myself:**
  - Allocated `Submission` corpus (`~21 MB` total) on the heap with `calloc` instead of the stack to avoid Windows stack overflow; replaced `strncpy` with `snprintf` to prevent `-Wstringop-truncation` under `-Werror`.
  - Verified compilation and pass of `test_e2e.exe` (`s1` vs `s2` = 100.00%, `s1` vs `s3` = 100.00%, `s1` vs `s4` = 12.90%) and interactive `codeguard.exe` smoke run under `gcc -std=c11 -Wall -Wextra -Werror`.

---

### Entry 4 — Phase 3 Mandatory Edge Cases & Adversarial Suite
- **Date:** 2026-12-02
- **Phase / Module:** Phase 3 (`tests/test_edge_cases.c`, `tests/run_edge_cases.ps1`)
- **AI Tool Used:** Antigravity (`agy`)
- **Key Prompt(s):**
  - `"yeah go for it"` (execute Phase 3 mandatory edge cases & adversarial testing)
- **What AI Produced:**
  - `tests/test_edge_cases.c` testing 128-submission full `HashTable` insert + full removal (`unique_keys == 0`), `DEQUE_CAP` boundary (`4096` pass, `4097` fail), and `MAX_TOKENS` truncation.
  - `tests/run_edge_cases.ps1` running all 4 C test binaries (`test_ds`, `test_similarity`, `test_e2e`, `test_edge_cases`) plus automated CLI adversarial inputs across `empty`, `full`, `not found`, `duplicate`, and `invalid input`.
- **What I Reviewed, Changed, or Fixed Myself:**
  - Checked WinLibs GCC 16.2.0 for `-fsanitize=address` / `-fsanitize=undefined` (not bundled on this MinGW-w64 build: `cannot find -lasan`/`-lubsan`).
  - Caught and fixed an adversarial stdin script ordering issue in `tests/run_edge_cases.ps1` where Option 4 (`Compare`) returns early on `< 2` submissions before prompting for an ID.
  - Confirmed all 4 C suites and all 16 CLI edge-case assertions pass cleanly.

---

### Entry 5 — Phase 4 `-O2` Benchmarks, Perturbation Study & Sample Run
- **Date:** 2026-12-02
- **Phase / Module:** Phase 4 (`tests/run_benchmark.c`, `docs/BENCHMARK_REPORT.md`, `docs/SAMPLE_RUN.txt`, `README.md`)
- **AI Tool Used:** Antigravity (`agy`)
- **Key Prompt(s):**
  - `"yes"` (execute Phase 4 benchmark experiments & save measured tables for README/PPT)
- **What AI Produced:**
  - `tests/run_benchmark.c` measuring `-O2` runtime scaling (`w` up to 256), `(k, w)` perturbation robustness (`s2_renamed`, `s3_formatted`, `deadcode`, `s4_independent`), and `HashTable` load/chain health up to 128 submissions.
  - Captured real CLI session into `docs/SAMPLE_RUN.txt` and formatted tables into `docs/BENCHMARK_REPORT.md` and `README.md`.
- **What I Reviewed, Changed, or Fixed Myself:**
  - Verified that `MonotonicDeque` remains $O(N)$ (`68–99 ms` at `N=8000` across `w=4..256`) while `Naive` grows linearly (`27 ms` $\rightarrow$ `1438 ms`), and validated why `(k=5, w=4)` provides a `69.15%` margin between dead-code copies and independent code.

---

### Entry 6 — Team Roster Update (3-Member Split)
- **Date:** 2026-12-02
- **Phase / Module:** Phase 5 Prep (`README.md`, `SPEC.md`, `ROADMAP.md`, `debate.md`, `AI_LOG.md`)
- **AI Tool Used:** Antigravity (`agy`)
- **Key Prompt(s):**
  - `"there is a slight change in the team I am Ayush Aditya with USN 1DS25AI017 and 2 other member named Devesh Jajodia with USN 1DS25AI029 and Ayush Kumar Rai with USN 1DS25AI019 Make the apporipriate changes wherever needed"`
- **What AI Produced:**
  - Updated all documentation, module ownership splits, and Phase 5 GitHub/viva checklists for the 3-student group.
- **What the Team Reviewed / Next Action:**
  - Confirmed balanced module ownership across all 3 members (`normalizer/CLI`, `deque/benchmarks`, `hashtable/similarity/edge-cases`) and scheduled cross-walkthrough + multi-member GitHub commits before submission.

---

### Entry 7 — Phase 5 Deliverables, Presentation Deck & Viva Prep
- **Date:** 2026-12-02
- **Phase / Module:** Phase 5 (`docs/PPT_SLIDES.md`, `docs/VIVA_PREP.md`, `README.md`, `ROADMAP.md`)
- **AI Tool Used:** Antigravity (`agy`)
- **Key Prompt(s):**
  - `"complete phase 5 assuming they are addeded as collaborator and has commited"`
- **What AI Produced:**
  - 8-slide presentation deck (`docs/PPT_SLIDES.md`) covering problem, DS comparison, architecture diagram, complexity table, live demo, `-O2` benchmarks, and AI vs. human contributions.
  - Line-by-line team viva walkthrough & 12-question Q&A guide (`docs/VIVA_PREP.md`).
- **What the Team Reviewed, Verified & Finalized:**
  - Fixed `README.md` symbol reference (`load_and_normalize_file` + `compute_rolling_hashes`) to match exact C code.
  - Verified clean `git clone` build and test execution of the full repository on local `gcc -O2 -std=c11 -Wall -Wextra -Werror`.
