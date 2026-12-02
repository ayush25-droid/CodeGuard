# CodeGuard — Team Mock Viva & Line-by-Line Walkthrough Guide

> **Rule from `1BAI303 Capstone AAT.pdf`:** *Every member must explain every line in the viva. Marks are given per student.*  
> Hold a 20-minute team walkthrough using this guide so all 3 members can explain **both** their own module and the rest of the codebase.

---

## 1. Per-Member Module Walkthrough Map

### Ayush Aditya (`1DS25AI017`) — `src/normalizer.c` + `src/main.c`
- **`normalize_buffer` (`src/normalizer.c`):** Single-pass scanner skipping whitespace, `//` line comments, and `/* */` block comments; collapses string/char literals to `'S'`/`'C'`, numbers to `'N'`, mapped C/C++ keywords via `KEYWORDS[]` (e.g., `for` $\rightarrow$ `'F'`, `while` $\rightarrow$ `'W'`, `return` $\rightarrow$ `'R'`), and all user identifiers to `'V'` (giving rename invariance).
- **`compute_rolling_hashes` (`src/normalizer.c`):** Computes 64-bit polynomial hashes (`base = 257ULL`) in $O(N)$ using `unsigned long long` modular arithmetic ($2^{64}$ wrap-around is well-defined in C11).
- **`main.c` (`AppState`, `read_int_in_range`, Options `0–8`):** Allocates `corpus[128]` (`~21 MB`) on the heap with `calloc` (prevents 1 MB Windows stack overflow), clears `stdin` overflow in `read_line_trimmed`, and frees `HashTable` + `corpus` cleanly on exit.

### Devesh Jajodia (`1DS25AI029`) — `src/deque.c` + `tests/run_benchmark.c`
- **`MonotonicDeque` (`src/deque.c`):** Circular array buffer of `DequeItem { hash_val, index }` with `front = 0, rear = -1, size = 0`.
- **`deque_push_back_monotonic`:** Pops rear items where `hash_val >= val` (`(rear - 1 + capacity) % capacity`) so hashes stay strictly non-decreasing and ties select the **rightmost** minimum (standard Winnowing rule).
- **`deque_pop_front_expired`:** Drops front items with `index < i - w + 1` in $O(1)$ per item.
- **`winnow_extract`:** Each of the $N$ hashes is pushed once and popped at most once $\implies$ **$O(N)$ total time**, independent of window width $w$.

### Ayush Kumar Rai (`1DS25AI019`) — `src/hashtable.c` + `src/similarity.c`
- **`HashTable` (`src/hashtable.c`):** `4099` prime buckets (`fp_hash % HT_BUCKETS`). Each `HashEntry` holds a linked list of `OccurNode { sub_id, pos }`.
- **`ht_insert`:** Rejects exact duplicate `(fp_hash, sub_id, pos)`, safely frees partial allocations on OOM, and updates `unique_keys`, `total_occurrences`, and `max_chain_len`.
- **`ht_remove_submission`:** Removes every `OccurNode` matching `sub_id`, **prunes empty `HashEntry` nodes** so deleted submissions don't leak or inflate load factor, and recomputes `max_chain_len`.
- **`compare_against_corpus` (`src/similarity.c`):** Deduplicates `target` fingerprints (`extract_unique_fps`), queries each unique hash once via `ht_search`, and uses `last_fp_seen[c] != fp_idx` so repeated code blocks inside a submission never count twice or push Jaccard $> 100\%$.

---

## 2. Top 12 Viva Questions & Crisp Answers

1. **Q: Where is the custom data structure doing the real work (no STL)?**  
   **A:** Every core structure is written from scratch in C11: `MonotonicDeque` (circular array in `src/deque.c`) performs $O(N)$ Winnowing fingerprint selection, and `HashTable` (linked `HashEntry`/`OccurNode` chains in `src/hashtable.c`) performs $O(1)$ average corpus indexing and matching. Zero C++ STL headers are used anywhere.

2. **Q: Why does `deque_push_back_monotonic` take $O(1)$ amortized time even though it has a `while` loop?**  
   **A:** Over an entire file of $N$ hashes, each element is pushed into the deque **once** and popped from either the rear or front **at most once**. Total pushes + pops $\le 2N$, so average cost per step is $O(1)$ and total `winnow_extract` runtime is $O(N)$.

3. **Q: Why use `>=` instead of `>` when popping from the rear in `deque_push_back_monotonic`?**  
   **A:** Standard Winnowing breaks ties in favor of the **rightmost** minimum so the selected fingerprint stays valid across as many upcoming windows as possible, reducing redundant fingerprints.

4. **Q: Why did you choose `(rear - 1 + d->capacity) % d->capacity` instead of `rear - 1`?**  
   **A:** Because `MonotonicDeque` is a **circular** array buffer: in C, `-1 % cap` is `-1` (negative index!), so adding `d->capacity` before `%` keeps the index in `[0, capacity - 1]`.

5. **Q: Why did Naive scanning beat the Monotonic Deque at `w = 4` in your `-O2` benchmark?**  
   **A:** At tiny window width $w=4$, a 4-iteration inner loop on contiguous cache lines has tiny constant factor compared to circular modulo `%` and helper calls; once $w \ge 16\text{–}256$, `MonotonicDeque` stays flat (`68–99 ms` at $N=8000$) while Naive explodes to `1438 ms` (**15.30x** slower).

6. **Q: Why not use a Min-Heap instead of a Monotonic Deque for Winnowing?**  
   **A:** A Min-Heap costs $O(\log w)$ per push/pop ($O(N \log w)$ total) and cannot remove an expired element at `i - w` in $O(1)$ without lazy deletion or a separate position map. A Monotonic Deque gives $O(N)$ total time and expires old indices cleanly at the front in $O(1)$.

7. **Q: Why use Separate Chaining instead of Open Addressing or a BST in `HashTable`?**  
   **A:** Removing a submission (`ht_remove_submission`) is clean with separate chaining—we unlink `OccurNode`s and `free()` empty `HashEntry` nodes without leaving tombstone slots (unlike open addressing) or needing 2-child BST deletion / tree rebalancing.

8. **Q: Why is `4099` chosen for `HT_BUCKETS`?**  
   **A:** `4099` is a prime number above the ~3,968 unique keys seen at full 128-submission capacity, reducing modulo clustering and keeping load factor $\alpha \le 0.9680$ with `max_chain_len = 6`.

9. **Q: How do you prevent Jaccard similarity from exceeding 100% if a submission repeats a loop?**  
   **A:** `src/similarity.c` extracts sorted unique fingerprints (`extract_unique_fps`) for each submission and uses a `last_fp_seen[c]` array during `ht_search` traversal so each shared fingerprint increments `shared_counts[c]` at most once per pair.

10. **Q: Why is `corpus` allocated with `calloc` in `main.c` instead of `Submission corpus[128]` on the stack?**  
    **A:** Each `Submission` struct is ~168 KB (`8192` tokens + `hashes` + `fingerprints` + `fp_positions`), so 128 of them require ~21.5 MB—exceeding Windows' default 1 MB stack limit. Heap allocation via `calloc` prevents stack overflow and zero-initializes all fields.

11. **Q: Why keep the token normalizer minimal instead of building a full C parser?**  
    **A:** Two reasons: (1) keeping the normalizer lightweight keeps the **Monotonic Deque** and **Hash Table** as the heart of the project, and (2) stripping comments/whitespace while collapsing identifiers to `'V'` already catches renamed/reformatted copies at **100.00%** while keeping unrelated code at **12.90%**.

12. **Q: How is `ht_remove_submission` guaranteed not to leak memory?**  
    **A:** It frees every matching `OccurNode`, frees the parent `HashEntry` whenever `entry->occurrences == NULL`, decrements `unique_keys`/`total_occurrences`, and `tests/test_edge_cases.c` verifies across 128 full submissions that removing all IDs leaves `unique_keys == 0`, `total_occurrences == 0`, and every bucket `NULL`.
