---
title: "Patterns and top problems"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Patterns and top problems

> **Prereqs:** the other pages in this section · **Home of:** pattern recognition and the practice list · **Used by:** [coding rounds](../18-interview/01-coding-rounds.md), daily DSA practice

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

Coding rounds reward fast pattern recognition. With about 15 patterns and three problems each (easy, medium, hard), plus mixed practice, most interview questions become familiar. This page is the index: the patterns, their signals, and a practice list to work through over the schedule.

## Mental model

A doctor's diagnostic chart: symptoms (problem wording, constraints) point to a short list of conditions (patterns), each with a standard treatment (template).

```
 read problem → constraints (n?) → signals → pattern → template → adapt → test edges
```

**Where the analogy breaks:** some problems combine two patterns (binary search on the answer + greedy check; BFS + bitmask state).

## Core concepts

### 1. The patterns and their signals
| Pattern | Signals | Easy / Medium / Hard example |
|---|---|---|
| Hashing | duplicates, counts, complements | Two Sum / Group Anagrams / Longest Consecutive Sequence |
| Two pointers | sorted array, pairs, in-place | Valid Palindrome / 3Sum / Trapping Rain Water |
| Sliding window | contiguous, longest/shortest with condition | Best Time to Buy Stock / Longest Repeating Char Replacement / Minimum Window Substring |
| Prefix sums | range sums, subarray sum = k | Range Sum Query / Subarray Sum Equals K / Count of Range Sum |
| Binary search | sorted, monotone feasibility | Binary Search / Koko Eating Bananas / Median of Two Sorted Arrays |
| Stack / monotonic stack | brackets, next greater | Valid Parentheses / Daily Temperatures / Largest Rectangle in Histogram |
| Linked list | in-place pointer manipulation | Reverse List / Reorder List / Merge k Sorted Lists |
| Trees (DFS) | hierarchical, return info up | Max Depth / LCA / Binary Tree Max Path Sum |
| BFS / graphs | shortest steps, levels, grids | Flood Fill / Rotting Oranges / Word Ladder |
| Topological sort | dependencies, ordering | Course Schedule / Course Schedule II / Alien Dictionary |
| Union-find | grouping, connectivity | Number of Provinces / Redundant Connection / Accounts Merge |
| Heap | top-k, k-way merge, scheduling | Kth Largest in Stream / Task Scheduler / Find Median from Data Stream |
| Backtracking | all combinations/permutations | Subsets / Combination Sum / N-Queens |
| Dynamic programming | optimal/count with overlapping choices | Climbing Stairs / Coin Change / Edit Distance |
| Greedy / intervals | local choice, scheduling | Merge Intervals / Non-overlapping Intervals / Minimum Interval to Include Each Query |
| Bit manipulation | xor tricks, subsets | Single Number / Counting Bits / Maximum XOR of Two Numbers |

### 2. Constraint → complexity
n ≤ 12 → O(n!); n ≤ 20 → O(2ⁿ); n ≤ 500 → O(n³); n ≤ 5000 → O(n²); n ≤ 10⁶ → O(n log n) or O(n).

### 3. Practice method
1. Learn a pattern with its template and three problems.
2. Revisit misses after 3 and 10 days (spaced).
3. Once several patterns are learned, do **mixed** timed sets so recognition is practised.
4. Aim for ~5–7 problems a week alongside the notes (~120–150 by the end of the plan).

### 4. Systems-flavoured problems
Many infra interviews swap a classic for a systems version: LRU cache, rate limiter, ring buffer, memory allocator, interval scheduler, topological build order: see [systems data structures](14-system-data-structures.md) and the [systems coding bank](../18-interview/04-systems-coding-bank.md).

### Running example: recognising a disguised pattern
"Minimum throughput needed so all GEMM tiles finish within T seconds, given tile sizes and a fixed number of engines" → feasibility is monotone in throughput → **binary search on the answer** with a greedy assignment check.

### 🔬 P2: Contest-level patterns
Segment trees with lazy propagation, bitmask DP over subsets, meet-in-the-middle, string algorithms (KMP, Z-function, suffix arrays), and max-flow.

## In my work

Prompts:
- Which patterns show up in compiler and runtime code you've written (graphs, intervals, heaps)?
- Pick three problems and solve them in both C++ and Python to decide your interview language.

## Across the industry

| Company style | Emphasis |
|---|---|
| Big tech general loops | classic patterns, mediums, clean code |
| Infra / systems teams | systems-flavoured problems, concurrency |
| Kernel / ML compiler teams | fewer LeetCode rounds, more domain coding (kernels, IR passes) |

## Gotchas

- **Memorising solutions** instead of patterns.
- **Practising only by topic** (blocked practice) and never mixed.
- **Skipping edge-case testing** in timed practice.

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
- [ ] Name the ~15 patterns and their signals.
- [ ] Map constraints to target complexity.
- [ ] Follow a spaced, mixed practice method.
- [ ] Recognise disguised patterns in systems-flavoured problems.

## References
- NeetCode 150 / Blind 75 problem lists.
- G. Laakmann McDowell, *Cracking the Coding Interview*.
- LeetCode study plans (patterns).
