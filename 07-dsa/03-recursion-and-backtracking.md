---
title: "Recursion and backtracking"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Recursion and backtracking

> **Prereqs:** [complexity](01-complexity.md) · **Home of:** recursion trees and backtracking · **Used by:** [dynamic programming](11-dynamic-programming.md), [graphs](10-graphs.md)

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
Many problems are "try every choice, depth-first". Recursion expresses that directly; backtracking adds undo and pruning so the search stays feasible. It's also the starting point of every DP solution.

## Mental model
Draw the recursion tree. Cost ≈ number of nodes × work per node. Backtracking walks the tree depth-first, keeping one path of state and undoing as it returns; pruning cuts whole subtrees.
```
              []
        [1]           []
    [1,2]  [1]     [2]    []          subsets of {1,2}: leaves = 2ⁿ
```

## Core concepts
**Template.**
```python
def backtrack(path, start):
    record(path)                      # or: if complete: record
    for i in range(start, n):
        if not valid(i): continue     # prune
        path.append(nums[i])          # choose
        backtrack(path, i + 1)        # explore
        path.pop()                    # undo
```
- **Subsets**: start index avoids reordering; 2ⁿ results.
- **Permutations**: `used[]` array instead of start; n! results.
- **Combinations / combination sum**: start index; for reuse, recurse with `i` instead of `i + 1`.
- **Duplicates**: sort, then skip `nums[i] == nums[i-1]` when `i > start` (same level).
- **Grids** (word search): mark cell visited, recurse to 4 neighbours, unmark.
- **N-queens**: one queen per row; sets for columns, `r - c` and `r + c` diagonals.

**Cost.** Output-sensitive: you can't beat the number of answers (2ⁿ, n!) if you must list them. Pruning helps when you only need valid or best ones.

**Recursion → iteration.** Deep recursion (10⁵ levels) overflows the stack; use an explicit stack or raise the limit carefully.

## In my work
Autotuners and schedulers search configuration spaces (tile sizes, unroll factors, core placements) the same way: depth-first choice with pruning by constraints such as "tiles must fit 64 KB of local memory". Good pruning is what makes exhaustive search over AIE mappings practical.

## Across the industry
| Problem | Shape | Typical pruning |
|---|---|---|
| Sudoku, N-queens | constraint satisfaction | constraint sets, most-constrained-first |
| Kernel autotuning | config search | hardware limits, cost model |
| Register allocation (exact) | graph colouring | early infeasibility |

## Gotchas
- Forgetting to undo state is the most common bug.
- Copy the path when recording (`res.append(path[:])`), not the reference.
- Duplicate-skip condition is `i > start`, not `i > 0`.
- If the same (index, remaining) state repeats, memoise: it's DP now.

## Recall
- Q:: Number of subsets of n items? ;; A:: 2ⁿ.
- Q:: What is pruning? ;; A:: Cutting branches early when they can't lead to a valid or better solution.
- Q:: Recursion depth risk? ;; A:: Stack overflow for deep recursion; convert to iteration if needed.
- Q:: N-queens approach? ;; A:: Backtracking row by row, tracking used columns and diagonals.
- Q:: Why undo after recursing? ;; A:: To restore state for the next choice.

## You can now…
- [ ] Write subsets, permutations and combination sum from the template
- [ ] Handle duplicate inputs without duplicate outputs
- [ ] Estimate cost from the recursion tree

## References
- Skiena, *The Algorithm Design Manual*, chapter on backtracking
- LeetCode patterns: subsets, permutations, N-queens
