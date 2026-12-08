---
title: "Patterns and top problems"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Patterns and top problems

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** ~15 patterns × (easy, medium, hard) and the top-40 interview list

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Name the pattern before writing code: most interview problems are one of ~15 patterns.
- Read the signals: input shape (sorted? graph? intervals?), the ask (count, min/max, all solutions), and constraints (n ≤ 20 → exponential; n ≤ 10⁵ → O(n log n)).
- Practise three problems per pattern (easy, medium, hard), timed, then revisit misses after 3 and 10 days.
- Once a pattern is learned, practise **mixed** sets so you learn to recognise it, not just apply it.
- 45-minute structure: clarify and examples (5) → approach and complexity (5–10) → code (20) → test and edge cases (5–10).

**Must-know numbers and formulas**
- Constraint → complexity: n ≤ 12 → O(n!) · n ≤ 20 → O(2ⁿ) · n ≤ 500 → O(n³) · n ≤ 5000 → O(n²) · n ≤ 10⁶ → O(n log n) or O(n).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *You see "k-th largest" or "top k". Which pattern?* — A heap of size k (O(n log k)), or quickselect for O(n) average.
2. *You see "minimum number of steps" on a grid or graph with unit weights. Which pattern?* — BFS from the source (multi-source BFS if there are several starts).
3. *You see "all subsets / permutations / combinations". Which pattern?* — Backtracking: choose, recurse, un-choose, with pruning.

</details>
<!-- p0:end -->

---

## Why it exists
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: Sorted array and a target pair or triple? ;; A:: Two pointers.
- Q:: Longest/shortest contiguous subarray with a condition? ;; A:: Sliding window.
- Q:: Next greater/smaller element? ;; A:: Monotonic stack.
- Q:: Connectivity or grouping that changes as edges are added? ;; A:: Union-find (disjoint set union).
- Q:: Order tasks with dependencies? ;; A:: Topological sort (Kahn's algorithm or DFS).
- Q:: Minimise or maximise a value where feasibility is monotone in it? ;; A:: Binary search on the answer.
- Q:: Overlapping subproblems with optimal substructure? ;; A:: Dynamic programming.
- Q:: Prefix lookups over many strings? ;; A:: Trie.

## You can now…
- [ ] TODO

## References
TODO
