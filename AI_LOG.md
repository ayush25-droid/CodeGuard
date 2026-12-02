# AI Usage Log (`AI_LOG.md`)

**Course:** 1BAI303 · Data Structures and Applications · III Semester · 2026–27  
**Project:** CodeGuard — Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)  
**Author:** `<Your Name>` (`<Your USN>`) — **Solo Project**  
**Policy:** AI tools were used as pair-programming assistants for brainstorming, spec structuring, boilerplate review, and test design. All core data structures (`MonotonicDeque` and `HashTable`) are implemented without STL, reviewed line-by-line, and tested by me.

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

### Entry 2 — *(Template: Core Data Structure Implementation)*
- **Date:** `YYYY-MM-DD`
- **Phase / Module:** `<e.g., Phase 1 — deque.c / hashtable.c>`
- **AI Tool Used:** `<e.g., Antigravity / Cursor / ChatGPT>`
- **Key Prompt(s):**
  - `"..."`
- **What AI Produced:** `<Brief summary>`
- **What I Changed, Debugged, or Fixed Myself:**
  - `<e.g., Fixed circular wrap-around index bug in deque_pop_front_expired; added missing free() for empty HashEntry bucket nodes in ht_remove_submission; wrote custom edge-case tests for k > token_len.>`

---

### Entry 3 — *(Template: Testing, Benchmarking & Viva Prep)*
- **Date:** `YYYY-MM-DD`
- **Phase / Module:** `<e.g., Phase 3/4 — Edge Cases & Benchmark>`
- **AI Tool Used:** `<e.g., Antigravity / Claude Code>`
- **Key Prompt(s):**
  - `"..."`
- **What AI Produced:** `<Brief summary>`
- **What I Changed, Debugged, or Fixed Myself:**
  - `<e.g., Verified zero leaks under AddressSanitizer; tuned rolling hash base/modulus; manually traced every function for viva readiness.>`
