---
title: "Recursion and backtracking"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Recursion and backtracking

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** recursion trees, subsets, permutations, pruning

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Recursion = base case + reduction to smaller subproblems; draw the recursion tree to see cost.
- **Backtracking** explores choices depth-first: choose → recurse → undo, pruning branches that can't succeed.
- Typical problems: subsets (2ⁿ), permutations (n!), combinations, N-queens, sudoku, word search.
- Pruning and ordering choices well cut the search dramatically.
- If subproblems repeat, add memoisation and it becomes dynamic programming.

**Must-know numbers and formulas**
- Subsets: 2ⁿ · permutations: n! · combinations C(n, k).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Template for backtracking?* — def bt(state): if goal: record; for choice in options: if valid: apply; bt(next); undo.
2. *How do you generate subsets without duplicates when input has duplicates?* — Sort first, then at each depth skip a choice equal to the previous one at the same level.
3. *When does backtracking become DP?* — When the same subproblems recur, so caching their results avoids exponential repetition.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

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
- Q:: Number of subsets of n items? ;; A:: 2ⁿ.
- Q:: What is pruning? ;; A:: Cutting branches early when they can't lead to a valid or better solution.
- Q:: Recursion depth risk? ;; A:: Stack overflow for deep recursion; convert to iteration if needed.
- Q:: N-queens approach? ;; A:: Backtracking row by row, tracking used columns and diagonals.
- Q:: Why undo after recursing? ;; A:: To restore state for the next choice.

## You can now…
- [ ] TODO

## References
TODO
