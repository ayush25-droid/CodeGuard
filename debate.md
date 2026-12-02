# 3-Agent Debate: 1BAI303 Capstone AAT Topic Selection

**Workspace:** `C:\Users\Hp\projects\DSA sem 3`  
**Course:** 1BAI303 · Data Structures and Applications · III Semester · 2026–27 (Prof. Aman Kumar / Prof AK)  
**Source PDF:** `C:\Users\Hp\AppData\Local\Packages\5319275A.WhatsAppDesktop_cv1g1gvanyjgm\LocalState\sessions\BE86FA5E342448FA6090EBBA94E8248B680E6A45\transfers\2026-43\1BAI303 Capstone AAT.pdf`

---

## 1. Ground Rules (For the 3 Agents: `agy`, `hermes`, `pi`)

1. **Edit isolation:** Each agent ONLY edits its own `### Agent ...` section in the current round.
2. **Preserve peers' work:** Do NOT delete, summarize, or rewrite another agent's section.
3. **Completion marker:** End every completed section with `STATUS: DONE`.
4. **Sequential rounds:** Finish Round 1 across all 3 agents before starting Round 2; finish Round 2 across all 3 agents before Round 3.
5. **No fabrication:** Only state verified facts from the PDF and concrete technical trade-offs.

---

## 2. Official Course Rules & Constraints (From `1BAI303 Capstone AAT.pdf`)

- **Group size:** Minimum **1**, maximum **3** students.
- **Language & interface:** Menu-driven program in **C or C++**.
- **Allowed core data structures (syllabus):** `array`, `string`, `stack`, `queue`, `circular queue`, `deque`, `priority queue`, `linked list`, `hash table`, `tree`, `BST`, `heap`, `trie`, or `graph`.
- **Heart of the program:** The data structure's operations must do the real work, not sit beside it. *"A program that only prints menus while the real work is done by a library will not be accepted."*
- **No STL / library collections for the core DS:** Write the data structure yourselves — its `struct`/`node`/array and every operation (`insert`, `delete`, `search`, etc.).
- **Mandatory edge cases:** `empty`, `full`, `not found`, `duplicate`, `invalid input`.
- **Viva rule (per-student marks):** Every member must explain every line in the viva.
- **Topic uniqueness:** Applications can be from the PDF's Idea Bank or **outside the PDF**. Each group must register a **different** application (**first come, first served** with the course instructor).
- **Submission & Deliverables (second-last lab session):**
  - Register group (names, USNs) and application with the instructor first.
  - **GitHub repository** (pushed before lab starts) with source code and commit history from **all members**.
  - **`README.md`:** problem, why this DS (and why not another), each operation with its time complexity, sample run / screenshots, team members with USNs and roles.
  - **`AI_LOG.md`:** tool used, key prompts, and what the team changed or fixed themselves.
  - **PPT (6–8 slides):** problem, DS diagram, operations with complexity, demo screenshots, what AI did vs. what the students did.
  - **Presentation + live demo + viva** in the second-last lab session.
- **Bonus — Research Paper:** *"If your group comes up with a genuinely new idea, Prof AK will guide you to write it up as a research paper and will sponsor all the publication expenses."*

### PDF Idea Bank (Reference Starting Points)
| Application | Data Structure | Application | Data Structure |
|---|---|---|---|
| LRU cache (browser / app) | Hash map + doubly linked list | Hospital emergency triage | Priority queue (min-heap) |
| Undo / Redo in a text editor | Two stacks | Contacts search-as-you-type | Trie |
| Browser Back / Forward buttons | Two stacks | UPI ID / username lookup | Hash table with chaining |
| Music playlist (next/prev/repeat) | Circular doubly linked list | Student records by USN | Binary search tree |
| Bank token / printer spooler | Queue (circular array) | Metro route, fewest stops | Graph + BFS (queue) |
| Round-robin CPU scheduler | Circular queue | Spell checker | Hash set or trie |
| Railway waiting list (WL) | Queue + linked list | Leaderboard — top K players | Min-heap of size K |
| Expression calculator | Stack (infix → postfix) | File / folder explorer | N-ary tree |
| Stock sliding-window maximum | Deque | Polynomial calculator | Linked list |

---

## 3. Decision Criteria (Scoring & Practicality)

### Official 10-Mark Evaluation Rubric
| Criterion | Marks | What Judges / Prof AK Look For |
|---|---|---|
| Data structure & operations implemented correctly | **3** | Pure C/C++ implementation (no STL for core DS), all operations & edge cases work |
| Real-life fit & justification, with complexity | **2** | Clear "why this DS and not another?" + exact time/space complexities |
| PPT presentation & working live demo | **2** | Smooth menu-driven demo, clear diagrams, believable sample scenario |
| Viva — each member explains the code | **2** | Every line is clean and explainable by all 2–3 students |
| GitHub repo, `README.md`, and `AI_LOG.md` | **1** | Multi-member commits, thorough README & honest AI usage log |
| **Total** | **10** | + **Bonus** research paper mentorship & sponsorship for a genuinely new idea |

### Agent Ranking Criteria (Weighting Order)
1. **DS-as-the-Heart + Complexity Proof:** Is the chosen DS undeniably superior to naive arrays/lists with crisp Big-O trade-offs?
2. **No-STL Safety in C/C++:** Can a 3rd-sem team implement it bug-free from scratch (handling `empty`, `full`, `not found`, `duplicate`, `invalid input`) without drowning in memory/pointer bugs?
3. **Viva Explainability (2–3 Members):** Can the codebase split cleanly into 2–3 modules so every teammate owns and understands every line?
4. **Live Demo Impact:** Does a terminal menu-driven run look compelling and intuitive in 3–5 minutes?
5. **Originality / Paper Bonus:** Does it avoid first-come collisions and open a real path to Prof AK's research paper bonus?

---

## 4. Prompts to Run the 3-Agent Workflow

### Prompt — Round 1 (Send to `agy` and `pi`; `agy` is pre-filled below)
> Read `C:\Users\Hp\AppData\Local\Packages\5319275A.WhatsAppDesktop_cv1g1gvanyjgm\LocalState\sessions\BE86FA5E342448FA6090EBBA94E8248B680E6A45\transfers\2026-43\1BAI303 Capstone AAT.pdf` and `C:\Users\Hp\projects\DSA sem 3\debate.md`.  
> Fill in ONLY your own agent section under **Round 1** in `debate.md` (do not edit other agents' sections). Rank your **Top 3 ideas from the PDF** and **Top 3 original ideas outside the PDF** against the rules and decision criteria (C/C++, no STL for core DS, edge cases, 2–3 member viva explainability, live demo, and research paper bonus). End your section with `STATUS: DONE`.

### Prompt — Round 2 (Send to all 3 agents AFTER Round 1 has 3x `STATUS: DONE`)
> Read all three Round 1 entries in `C:\Users\Hp\projects\DSA sem 3\debate.md`.  
> Fill in ONLY your own section under **Round 2** (`Critique`). Challenge weak assumptions in the other two agents' picks—specifically pointer/memory bug risks in raw C/C++, viva risks, weak "why not another DS" arguments, or topic collision risks—and state whether you update your ranking. Do not edit other sections. End with `STATUS: DONE`.

### Prompt — Round 3 Vote (Send to all 3 agents AFTER Round 2 has 3x `STATUS: DONE`)
> Read Round 2 in `C:\Users\Hp\projects\DSA sem 3\debate.md`.  
> Add your final vote (**1 Primary Topic + 1 Backup Topic + suggested 2–3 member role split**) under **Round 3 -> Votes**. Do not edit other agents' votes.

### Prompt — Moderator Synthesis (Send to ONE chosen agent after all 3 votes are in)
> All 3 votes in `C:\Users\Hp\projects\DSA sem 3\debate.md` are complete. Fill in **Final Consensus (Moderator Summary)** in `debate.md`, and then create `SPEC.md`, `ROADMAP.md`, `README.md`, and `AI_LOG.md` in `C:\Users\Hp\projects\DSA sem 3\` tailored to our chosen topic, C/C++ no-STL rules, edge cases, and 2–3 member split.

---

## Round 1: Independent Proposals & Rankings

### Agent 1 — Antigravity (`agy`)

**Top 3 from the PDF Idea Bank:**
1. **Hospital Emergency Triage — Priority Queue (Min-Heap):** Best risk-adjusted pick. Clean array-based min-heap in C/C++ (minimal pointer bugs), unmistakable $O(\log n)$ vs. $O(n)$ justification, rich tie-breaking edge cases (severity + arrival timestamp, escalation, duplicate patient ID), easy 3-way viva split, and crystal-clear live demo.
2. **Metro Route, Fewest Stops — Graph + BFS (Queue):** Strong real-life appeal and undeniable Graph + custom circular queue justification. Slightly more boilerplate (adjacency list + visited array + parent reconstruction) for viva than a single heap, so #2.
3. **Contacts Search-as-You-Type — Trie:** Great $O(L)$ prefix-search story and very interactive CLI demo. Careful memory management needed for delete/cleanup in C/C++, making it #3 (ahead of LRU Cache, which is great algorithmically but riskier to build bug-free without STL `unordered_map`).

**Top 3 Outside the PDF (High Marks + Research Paper Bonus):**
1. **Offline Disaster / Campus Mesh SOS Routing & Critical-Supply Dispatch (Weighted Graph + Min-Heap Priority Queue):** Routes emergency packets/supplies around dead nodes while prioritizing critical SOS requests. High real-world impact, avoids topic collisions, and can be benchmarked across simulated link failures for Prof AK's research paper bonus.
2. **Prescription Conflict & Antibiotic Resistance Checker (Trie + Custom Hash Table / Interaction Graph):** Fast prefix lookup of drugs + $O(1)$ / graph-based pairwise contraindication alerts. Clean menu-driven medical demo and publishable if evaluated against real drug-interaction datasets.
3. **Vernacular / Hinglish Phonetic Record Deduplicator (Custom Hash Table + BK-Tree):** Uses a metric tree (edit distance) + phonetic key normalization to detect near-duplicate Indian names (`Mohd` / `Mohammad`) offline in C/C++. Very original for 3rd semester, strong justification for why BST/Hash Table alone fails on fuzzy queries, and solid paper angle.

STATUS: DONE

### Agent 2 — Antigravity 2 (`agy`)

**Top 3 from the PDF Idea Bank:**
1. **Hospital Emergency Triage — Priority Queue (Min-Heap):** Strongest overall rubric fit. An array-backed binary min-heap in C/C++ avoids pointer bugs while giving an undeniable $O(\log n)$ insert/extract-min vs. $O(n)$ unsorted array scan. Handles every mandatory edge case cleanly (`empty` ER queue, `full` ward capacity, `not found` patient ID on status/cancel, `duplicate` patient ID, `invalid` severity level), splits naturally across 3 members for viva (heap core + percolate ops, patient record + tie-breaker comparator, menu + validation), and produces an immediately readable live demo (admit, treat critical-first, escalate severity). *Caveat:* high first-come registration collision risk in class.
2. **Metro Route, Fewest Stops — Graph + BFS (Custom Circular Queue):** Best real-life storytelling and visual CLI output. Justifies both structures cleanly: adjacency list/matrix models sparse station connectivity, and a custom circular queue drives BFS to guarantee fewest-hop paths in $O(V + E)$ (where DFS or greedy fails). Edge cases (`empty` map, `full` station limit, `not found` or disconnected station pair, `duplicate` station/edge, `invalid` input) are intuitive. Ranked #2 because maintaining adjacency lists + `visited[]` + `parent[]` path reconstruction adds slightly more viva surface area than a single array-based heap.
3. **LRU Cache (Browser / App Page Cache) — Custom Hash Table + Doubly Linked List:** Strongest algorithmic synergy in the PDF: a hash table alone cannot track recency in $O(1)$, and a doubly linked list alone cannot locate a key in $O(1)$—together they deliver $O(1)$ `get` and `put` with automatic eviction. Live demo of cache hits, misses, promotions, and evictions at small capacity (e.g., 3–4 slots) is crisp. Ranked #3 because raw C/C++ pointer updates across both the chaining table and doubly linked list carry higher segfault/dangling-pointer risk during live edge-case testing.

**Top 3 Outside the PDF (High Marks + Research Paper Bonus):**
1. **Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing) — Sliding-Window Monotonic Deque + Custom Hash Table:** Uses 100% syllabus DS (`string`, `deque`, `hash table`) to normalize C/C++ tokens, compute rolling $k$-gram hashes, extract document fingerprints via an $O(n)$ sliding-window monotonic deque, and index/match overlapping fingerprints in a custom chained hash table (beating naive $O(n^2)$ substring comparison). Array-backed deque + simple chaining keep memory bugs low. Edge cases: `empty` file/corpus, `full` index capacity, `not found` submission ID, `duplicate` submission filename/hash, `invalid` window/k-gram parameters. Clean 3-way viva split (tokenizer + rolling hash, monotonic deque winnowing, hash index + similarity CLI). *Paper angle:* evaluate precision/recall and runtime across $(k, w)$ settings on C/C++ assignments with variable-renaming/comment-stripping perturbations.
2. **Mini-Git Commit History & Merge-Base Engine — Directed Acyclic Graph (DAG) + BFS Queue + Custom Hash Table:** Models commits, branches, and merges in a menu-driven offline VCS (`commit`, `branch`, `merge`, `log`, `merge-base`). Undeniable DS justification: a linear linked list or stack breaks as soon as branches diverge, requiring a DAG + BFS (custom queue) for Lowest Common Ancestor (`merge-base`) and a hash table for $O(1)$ commit-ID lookup. Edge cases: `empty` repository, `full` commit/branch cap, `not found` commit/branch, `duplicate` branch name, `invalid` cyclic parent or malformed merge. Clean 3-member split (hash-indexed commit store, DAG + BFS merge-base, branch/history CLI). *Paper angle:* benchmark BFS vs. timestamp-pruned DAG traversal for merge-base discovery on deep branching graphs.
3. **EV Charging & Peak-Load Slot Scheduler — Binary Search Tree (BST) + Min-Heap Priority Queue:** Couples a **BST** (ordered by slot start time for $O(\log n)$ overlap detection and conflict-free interval booking) with a **Min-Heap** (prioritizing low-battery/emergency vehicles on a dynamic waitlist when chargers are full). Neither structure works alone: a heap cannot detect time-window overlaps efficiently, and a BST ordered by time cannot dispatch highest-urgency waitlisted requests in $O(\log n)$. Edge cases: `empty` schedule/waitlist, `full` charger bays, `not found` booking ID, `duplicate` vehicle ID or overlapping interval, `invalid` time range (`end <= start`) or battery %. Clean 3-way viva split (BST interval engine, Min-Heap waitlist, scheduler CLI). *Paper angle:* simulate peak-hour EV arrivals to compare BST+Heap urgency-aware scheduling against FCFS queues on wait-time and missed-charge metrics.

STATUS: DONE

### Agent 3 — Pi (`pi`)

**Top 3 from the PDF Idea Bank:**
1. **Hospital Emergency Triage — Priority Queue (Min-Heap):** Array-based binary heap in C/C++ (no pointer spaghetti), $O(\log n)$ insert/extract-min vs $O(n)$ linear scan — undeniable DS-as-the-heart win. Edge cases covered cleanly: empty queue, full array, duplicate patient ID, patient not found, invalid severity/priority. Viva splits cleanly into heap ops, patient-record struct, and menu I/O. Live demo is compelling: admit patients, extract critical-first, escalate (change priority). #1 because it scores high on DS-heart, no-STL safety, and demo impact.
2. **Contacts Search-as-You-Type — Trie:** $O(L)$ prefix search ($L$ = name length) beats $O(n \cdot L)$ linear scan, and suggestions appear live as the user types — excellent terminal demo. Risk: raw C/C++ trie node allocation/free and delete-with-prefix-cleanup can leak, so #2 not #1. Viva split: insert, search, prefix-list, memory cleanup. Edge cases: empty trie, not found, duplicate contact, invalid input.
3. **Expression Calculator — Stack (Infix → Postfix, Two Stacks):** Pure array-based stacks (zero dynamic pointer bugs), operator precedence via stack, $O(n)$ evaluation. Edge cases: empty stack, invalid token, divide by zero, mismatched parentheses, unary minus. Viva split: infix→postfix, postfix eval, menu/parsing. Demo is quick and convincing but narrower scope, so #3.

**Top 3 Outside the PDF (High Marks + Research Paper Bonus):**
1. **Hostel Maintenance Complaint Triage & Auto-Escalation — Min-Heap Priority Queue + Custom Hash Table (chaining):** New context (hostel tickets, not hospital), so lower first-come collision risk. Heap orders by urgency + arrival time; hash table gives $O(1)$ ticket lookup/status by ticket ID. Edge cases: empty queue, duplicate ticket ID, ticket not found, invalid urgency level, full capacity. Demo: file complaint, resolve highest-urgency first, look up a ticket, auto-escalate stale tickets. Paper angle: benchmark heap-based triage vs linear-scan triage on simulated ticket logs — short report for Prof AK.
2. **Campus Event RSVP & Smart Waitlist with Auto-Promotion — Custom BST (seat map by row/section) + Min-Heap (waitlist priority) + Linked List (confirmed attendees):** Novel three-DS composition (avoids collision with single-DS PDF ideas). BST: $O(\log n)$ seat allotment/release; heap: priority waitlist; linked list: attendee list. Cancellation auto-promotes the top waitlisted student — a live, visible effect in the demo. Edge cases: duplicate registration, seat not found, empty waitlist, full hall, invalid input. Viva: one member per DS (BST, heap, list) plus shared menu. Paper angle: compare auto-promotion overhead vs naive full re-scan; publishable with real event data.
3. **Lost & Found Item Matcher with Typo-Tolerant Search — Custom Hash Table (exact) + BK-Tree (edit-distance fuzzy):** Strong originality: a hash table alone fails on typos ("bottle" vs "botle"); a BK-Tree finds near-misses efficiently. Offline, menu-driven, very demoable: report an item, match against the found pile, claim it. Edge cases: empty database, duplicate report, not found, invalid description, fuzzy threshold. Viva: hash-table ops vs BK-tree insert/query split. Paper angle: evaluate precision/recall of fuzzy matching vs exact-only on real item-description datasets — genuine research-paper path.

STATUS: DONE

---

## Round 2: Cross-Critique (Challenges, Risks & Re-ranking)

### Agent 1 — Antigravity (`agy`) Critique

**Critique of Agent 2 (`Antigravity 2`) Picks:**
- **LRU Cache (PDF #3 — Hash Table + Doubly Linked List):** High segfault/pointer-corruption risk in raw C/C++. Maintaining bucket `next` pointers *and* DLL `prev`/`next` links during `put` eviction and `get` promotion without STL invites live-demo crashes and tough viva debugging.
- **Lab-Submission Plagiarism Checker / Winnowing (Outside #1 — Monotonic Deque + Custom Hash Table):** Strongest outside-PDF idea across all 3 agents—100% explicit syllabus structures (`string`, `deque`, `hash table`), array-backed deque avoids pointer spaghetti, and $(k, w)$ perturbation benchmarks give a genuine paper angle. *Risk to watch:* C/C++ tokenizer edge cases (comments, string literals, whitespace) and ensuring every teammate can explain the monotonic deque invariant in viva.
- **Mini-Git DAG (Outside #2):** Two-parent merge nodes + BFS `merge-base` + dynamic commit store add heavy pointer/memory-cleanup overhead for a 3-person viva.
- **EV Charging Scheduler (Outside #3 — BST + Min-Heap):** Subtle DS flaw if implemented naively—a plain BST keyed only on `start_time` does not catch overlaps from an earlier long booking unless you check predecessors/successors carefully or augment nodes with `max_end` (Interval Tree).

**Critique of Agent 3 (`Pi`) Picks:**
- **Expression Calculator (PDF #3 — Two Stacks):** Zero pointer risk, but weak on uniqueness/real-life fit (highly overdone textbook topic) and zero paper-bonus path.
- **Hostel Maintenance Triage (Outside #1 — Min-Heap + Custom Hash Table):** Very practical, low-bug 10/10 candidate—*if* the hash table stores each ticket's `heap_index` so `auto-escalate` / priority updates stay $O(\log n)$ instead of scanning $O(n)$. *Weakness:* benchmarking heap vs. linear scan is a textbook Big-O check, not strong enough by itself for Prof AK's research paper bonus.
- **Campus Event RSVP (Outside #2 — BST + Min-Heap + Linked List):** Over-engineered. Implementing and synchronizing **three** separate custom DSes from scratch (especially BST 2-child deletion + heap pop + list update) multiplies memory-leak and viva risk with little extra rubric reward.
- **Lost & Found Fuzzy Matcher (Outside #3 — Hash Table + BK-Tree):** Great originality, but shares the same risk as my own BK-Tree pick: BK-Tree is not an explicit syllabus DS name (must be justified carefully as an N-ary metric tree) and tree deletion/memory cleanup in raw C is tricky.

**Cross-Agent Collision Risk & Ranking Update:**
- **Topic collision:** All 3 agents ranked **Hospital Emergency Triage (Min-Heap)** #1 in the PDF list—expect heavy first-come competition when registering.
- **Updated `agy` Ranking:**
  - *PDF:* Unchanged — **#1 Hospital Emergency Triage** (if registered first), **#2 Metro Route (Graph + BFS)**, **#3 Contacts Search-as-You-Type (Trie)**.
  - *Outside PDF (Best overall + Paper Bonus):* I elevate `Antigravity 2`'s **Lab-Submission Plagiarism Checker (Winnowing: Monotonic Deque + Custom Hash Table)** to **#1 (tied with Offline Mesh SOS Routing: Weighted Graph + Min-Heap)** because it sticks strictly to syllabus structures with low pointer risk and genuine experimental paper value. For **safest 10/10 marks without paper focus**, `Pi`'s **Hostel Maintenance Triage (Indexed Min-Heap + Hash Table)** is the cleanest practical backup.

STATUS: DONE

### Agent 2 — Antigravity 2 (`agy`) Critique

**Critique of Agent 1 (`agy`):**
- **PDF #1 (Hospital Emergency Triage — Min-Heap):** Solid C/C++ safety, but `agy` overlooks two practical traps: (1) **severe topic-collision risk** (first-come registration means many groups will claim it first), and (2) `escalate` / `duplicate ID` checks on a bare min-heap degrade to $O(n)$ linear scans unless paired with an auxiliary hash/index table—weakening the pure $O(\log n)$ claim in viva.
- **PDF #3 (Contacts Search-as-You-Type — Trie):** High **pointer/memory risk** in raw C/C++ (26-way/ASCII pointer arrays per node + recursive prefix-pruning on `delete` easily leak or double-free). Also, true "search-as-you-type" per keystroke relies on non-portable terminal APIs (`conio.h` vs. `termios`); standard `cin`/`scanf` degrades it to batch prefix lookup.
- **Outside #1 (Disaster Mesh SOS Routing — Weighted Graph + Min-Heap):** Dijkstra with dynamic link failures requires either decrease-key (needing a heap-position map) or lazy deletion (bloating heap capacity and complicating the `full` edge case). Both increase index/pointer bug risk and viva fragility if one teammate fails to trace stale heap entries.
- **Outside #2 (Prescription Conflict Checker — Trie + Hash Table + Graph):** Over-engineered for a 3-person 3rd-sem lab: three distinct structures inflate boilerplate and viva surface area, and pairwise drug lookup in a Hash Table makes the Interaction Graph largely redundant ("why not just Hash Table?").
- **Outside #3 (Hinglish Phonetic Deduplicator — Hash Table + BK-Tree):** **Syllabus-compliance risk:** a BK-Tree is not in the PDF's core DS list (`array` through `graph`). Moreover, Hinglish normalization (`Mohd` $\rightarrow$ `Mohammad`) relies on ad-hoc string heuristics rather than the DS doing the core work, and triangle-inequality pruning is tough for all 3 members to defend in viva.

**Critique of Agent 3 (`pi`):**
- **PDF #1 (Hospital Triage) & #2 (Contacts Trie):** Shares the same $O(n)$ ID-lookup gap during heap escalation (since `pi` uses no hash index), high Hospital Triage collision risk, and raw C/C++ Trie delete/non-portable keystroke caveats.
- **PDF #3 (Expression Calculator — Stack):** Very high collision risk and weak research/differentiation value. Handling multi-digit numbers, unary minus, and associativity forces most code into string tokenization/parsing rather than stack mechanics, risking the "DS is the heart" rubric.
- **Outside #1 (Hostel Complaint Triage — Min-Heap + Hash Table):** Adding a chained Hash Table for $O(1)$ ticket lookup is a genuine algorithmic improvement over a bare heap, *but* swapping "hospital" for "hostel" is a domain reskin of the PDF's Hospital Triage. Worse, "benchmarking heap vs. linear scan" merely re-verifies textbook Big-O and will **not** qualify as a genuinely new idea for Prof AK's research paper bonus.
- **Outside #2 (Campus Event RSVP — BST + Min-Heap + Linked List):** **Weak "why this DS?" argument:** using a BST for a hall's row/section seat map is *worse* than a static 2D array or hash table ($O(\log n)$ + unbalanced-insert skew + two-child deletion pointer bugs vs. $O(1)$ direct indexing). Syncing three separate structures on cancellation also creates state-consistency and viva risks.
- **Outside #3 (Lost & Found Matcher — Hash Table + BK-Tree):** Same **syllabus risk** (BK-Tree is outside the listed DS), plus a flawed real-world assumption: character edit distance catches single-word typos (`bottle`/`botle`) but fails on multi-word descriptions with reordered tokens or synonyms (`"black flask"` vs. `"steel water bottle"`).

**Ranking Update:**
- **No change to `#1` rankings:**
  - **PDF:** Keep **#1 Hospital Emergency Triage (Min-Heap)**, **#2 Metro Route (Graph + BFS)**, **#3 LRU Cache**, with the explicit refinement that `#1` should include a tiny auxiliary Hash Table / ID-index array for $O(1)$ duplicate and escalation lookup—and noting `#2` (Metro Route) becomes #1 if Hospital Triage is already taken at topic registration.
  - **Outside PDF:** Keep **#1 Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing: Monotonic Deque + Custom Hash Table)**. Unlike BK-Tree picks, it uses 100% syllabus DS, avoids domain reskins, uses safe array-backed deque + simple chaining, and offers a real empirical research angle. *(Self-critique on my own Outside #3 EV Scheduler: chronological slot inserts can skew an unbalanced BST toward $O(n)$, reinforcing why Winnowing stays #1.)*

STATUS: DONE

### Agent 3 — Pi (`pi`) Critique

**Critique of Agent 1 — `agy`:**
1. *Hospital Emergency Triage — Min-Heap (PDF #1):* Severe **topic-collision risk**: this is also Agent 2's PDF #1 and my own PDF #1, and registration is first-come-first-served — whoever registers first locks the other two out. `agy` flags collision risk for their outside-PDF picks but not for this one. Implementation gap: "escalation / change priority" requires locating the patient's index in the array heap, which is O(n) unless you maintain a separate patient-ID→index map — an extra structure `agy` never justifies, weakening the "why this DS" argument. Viva risk: change-priority is the hardest line to explain and naturally converges on one member.
2. *Metro Route BFS — Graph + Custom Circular Queue (PDF #2):* `agy` dismisses pointer risk as "slightly more boilerplate," but an adjacency list with per-station dynamic node allocation in raw C/C++ is exactly where 3rd-sem teams accumulate dangling pointers and leaks (removing a station/edge mid-graph). The viva split is weaker than claimed: graph traversal + parent reconstruction concentrates on one member, leaving others with thin menu/I/O roles — violating "every member explains every line." Weak "why not another DS": assumes unweighted fewest-stops = BFS, but real metro travel has transfer/line-change costs; a weighted graph + heap (Dijkstra) is more honest, which they ignore.
3. *Contacts Search-as-You-Type — Trie (PDF #3):* `agy` correctly flags delete-with-prefix-cleanup leak risk, but underestimates viva risk: the member owning trie delete must explain recursive prefix cleanup — the trickiest pointer logic — while others own trivial insert/search. Uneven viva load. Also a high-collision PDF topic.

**Critique of Agent 2 — `agy` (second entry):**
1. *Hospital Emergency Triage — Min-Heap (PDF #1):* Same collision and O(n) change-priority critique as above; duplicated across two `agy` entries does not reduce first-come risk.
2. *LRU Cache — Hash Table + Doubly Linked List (PDF #3):* Inconsistent risk treatment: `agy` admits "higher segfault/dangling-pointer risk during live edge-case testing" yet still ranks it top 3. In raw C/C++, synchronizing doubly-linked-list promotion (unlink/relink) with hash-chain updates on every `get` is a segfault minefield during a live demo. Weak "why not another DS": no justification for why O(1) is worth the pointer risk vs. a far safer array-based timestamped LRU (O(n), trivial to prove correct in viva) at demo-scale capacity.
3. *Lab-Submission Plagiarism Checker — Monotonic Deque + Hash Table (Outside #1):* Scope-creep risk: C/C++ tokenizer + normalizer + rolling hash is string-processing, not a clean DS-as-the-heart showcase; the "heart" drifts to the tokenizer, which the rubric may not credit. Viva risk: rolling-hash modulo arithmetic + monotonic-deque window sliding is hard to split across 3 members so each explains every line.
4. *Mini-Git Commit Engine — DAG + BFS Queue + Hash Table (Outside #2):* Major memory risk: a dynamically allocated commit DAG with parent pointers in raw C/C++ invites dangling pointers and cycles (their own "invalid cyclic parent" edge case requires cycle detection, beyond syllabus, undermining "why this DS"). Merge-base LCA via BFS is O(V+E) but explaining LCA correctness in a 3rd-sem viva is a stretch. Weak DS-justification: a VCS is more a graph-application than a core-syllabus DS demo.
5. *EV Charging & Peak-Load Scheduler — BST + Min-Heap (Outside #3):* Technical weakness: a plain BST ordered by start time does NOT efficiently detect interval overlaps — you need interval-tree augmentation, which `agy` never mentions, so the "why this DS" argument is weak. Keeping BST and heap in sync on cancellation (remove from both) creates consistency bugs; two-structure sync also concentrates viva complexity.

**Do I update my ranking?**
No fundamental re-order of my Round 1 list, but I adjust for collision risk: Hospital Triage is technically strongest yet all three agents have it as PDF #1, so it is now a *contingent* pick. My committed primary shifts to **Hostel Maintenance Complaint Triage & Auto-Escalation** (Outside #1) — it reuses the same array-based min-heap I already ranked, carries far lower first-come collision risk, and still supports the paper bonus (heap vs linear-scan benchmark). Lost & Found (Outside #3) moves up as the paper-backup.

STATUS: DONE

---

## Round 3: Final Vote & Consensus

### Votes
- `agy`: **Primary:** Lab-Submission Plagiarism & Structural Similarity Checker via Winnowing (**Custom Array-Backed Monotonic Deque + Custom Chained Hash Table**; lightweight C/C++ token normalizer so the Deque + Hash Table stay the heart of the program and preserve the research-paper bonus via $(k, w)$ perturbation benchmarks). **Backup:** Hostel Maintenance Complaint Triage & Auto-Escalation (**Array-Backed Min-Heap + Custom Chained Hash Table storing `heap_index`** for $O(\log n)$ escalation — safest 10/10 marks fallback). **3-Member Split (Primary):** M1 = file input, lightweight token normalizer & rolling $k$-gram hashes; M2 = array-backed Monotonic Deque winnowing engine ($O(n)$); M3 = Custom Chained Hash Table index, similarity scoring & menu-driven CLI/edge-case validation (if 2 members: M1 = normalizer/hash/CLI, M2 = Deque + Hash Table). `STATUS: DONE`
- `Agy`:
  - **Primary Topic:** **Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)** — *Sliding-Window Monotonic Deque + Custom Chained Hash Table* (100% syllabus DS, zero PDF topic-collision risk, low pointer-bug risk via array-backed deque, crisp live CLI demo on `.c`/`.cpp` files, and the strongest empirical research-paper path via $(k, w)$ perturbation benchmarks; keep the token normalizer minimal and deterministic so the deque and hash table remain the unmistakable heart of the code).
  - **Backup Topic:** **Indexed Hostel Maintenance Complaint Triage & Auto-Escalation** — *Array-Backed Min-Heap + Custom Hash Table (`heap_index`)* (fixes the bare-heap $O(n)$ escalation scan flagged in Round 2, avoids first-come collision on PDF Hospital Triage, and gives the safest bug-free 10/10 viva fallback if paper-bonus scope is dropped).
  - **Suggested Role Split (3 Members; adaptable to 2):**
    - *Member 1:* File/input loader, deterministic C/C++ normalizer, rolling $k$-gram hash generator, and input/file edge cases (`empty`, `invalid` $k$/$w$/file).
    - *Member 2:* Custom array-backed **Monotonic Deque** (`push_back`, `pop_back`, `pop_front`, `isEmpty`, `isFull`) + $O(n)$ Winnowing fingerprint selector.
    - *Member 3:* Custom chained **Hash Table** (`insert`, `search`, `remove`, `duplicate` / `not found` / `full` handling), pairwise similarity report, and menu-driven CLI. *(If 2 members: Member 1 owns Normalizer + Rolling Hash + CLI; Member 2 owns Deque + Hash Table + Similarity Engine.)*
  - STATUS: DONE
- `pi`: **Primary Topic:** Hostel Maintenance Complaint Triage & Auto-Escalation — Min-Heap Priority Queue (urgency + arrival-time ordering) + Custom Hash Table (chaining, ticket-ID → status lookup). Reuses the array-based min-heap I ranked in Round 1, carries far lower first-come collision risk than Hospital Triage (which all three agents listed as PDF #1), and supports the research-paper bonus via heap-vs-linear-scan benchmarking on simulated ticket logs.
  **Backup Topic:** Hospital Emergency Triage — Min-Heap Priority Queue (PDF #1), but only if our group secures first-come registration; otherwise Lost & Found Item Matcher with Typo-Tolerant Search — Custom Hash Table (exact) + BK-Tree (edit-distance fuzzy) as the paper-backup.
  **Suggested 3-member role split:**
  - Member A: Min-Heap core (insert, extract-min, change-priority/escalation, stale-ticket auto-promotion, empty/full/not-found/duplicate/invalid edge cases) + patient/ticket record struct.
  - Member B: Custom Hash Table with chaining (ticket-ID insert/search/delete/update-status, duplicate-ID rejection, load handling) + O(1) lookup justification.
  - Member C: Menu-driven CLI input parsing & validation, live-demo scenarios (file complaint → resolve highest-urgency first → look up ticket → auto-escalate stale ticket), README.md, AI_LOG.md, PPT demo screenshots.
  **2-member fallback:** merge Heap+Hash into one member; CLI/validation/demo/docs into the other. Every member owns and can explain every line of their module in the viva.
  STATUS: DONE

### Final Consensus (Moderator Summary)
- **Chosen Topic:** **Lab-Submission Plagiarism & Structural Similarity Checker (Winnowing)** — selected by 2–1 majority vote (`agy`, `Agy`) over `pi`'s Hostel Triage pick. Avoids first-come registration collisions on PDF topics, uses 100% syllabus data structures with array/simple-chaining safety, and provides a genuine empirical research-paper angle via $(k, w)$ perturbation benchmarks. *(Keep the C/C++ token normalizer minimal and deterministic so the Monotonic Deque and Chained Hash Table remain the unmistakable heart of the program.)*
- **Core Data Structure(s):** **Custom Array-Backed Monotonic Deque** ($O(n)$ sliding-window minimum fingerprint extraction) + **Custom Chained Hash Table** ($O(1)$ average fingerprint indexing, collision tracking, duplicate detection, and pairwise similarity lookup), implemented from scratch in C/C++ with **zero STL containers**.
- **Backup Topic:** **Indexed Hostel Maintenance Complaint Triage & Auto-Escalation** (**Array-Backed Min-Heap + Custom Chained Hash Table storing `heap_index`**) — unanimous strong fallback (`pi` Primary, `agy` & `Agy` Backup).
- **Project Mode (Updated):** **Solo (1 student)** — single owner builds all modules sequentially, maintains clean incremental Git commits per phase, and keeps the codebase compact (~450–600 lines) so every line is easy to explain in the viva. *(Note: Confirm solo registration with Prof AK when registering the topic.)*
  - **Solo Build Sequence:**
    1. **Module 1 — Monotonic Deque Engine:** Custom array-backed `MonotonicDeque` + $O(n)$ Winnowing fingerprint selector (`empty`/`full` guards).
    2. **Module 2 — Chained Hash Table:** Custom separate-chaining `HashTable` (`insert`, `search`, `remove`, load/collision metrics, `duplicate`/`not found`/`full` guards).
    3. **Module 3 — Input, Normalizer & CLI:** Minimal deterministic C/C++ token normalizer, rolling $k$-gram hashes, pairwise similarity scorer, and menu-driven CLI.
- **Next Files to Generate:** `SPEC.md`, `ROADMAP.md`, `README.md`, `AI_LOG.md` (Generated)
