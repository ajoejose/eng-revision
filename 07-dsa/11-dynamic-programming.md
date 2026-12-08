---
title: "Dynamic programming"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dynamic programming

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** 1D/2D, knapsack, LIS/LCS, intervals, state design

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- DP = optimal substructure + overlapping subproblems; solve each subproblem once.
- Steps: define the **state**, write the **transition**, set **base cases**, choose the **order** (top-down memo or bottom-up table), then optimise space.
- Families: 1D (climbing stairs, house robber), 2D grids, knapsack (0/1, unbounded), sequences (LIS, LCS, edit distance), intervals (burst balloons), bitmask (TSP on small n), trees.
- Space often drops from O(n·m) to O(m) by keeping only the previous row.
- If the state space is too big, rethink the state or look for a greedy property.

**Must-know numbers and formulas**
- Complexity = number of states × work per transition.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Edit distance recurrence?* — dp[i][j] = dp[i−1][j−1] if a[i]==b[j], else 1 + min(dp[i−1][j], dp[i][j−1], dp[i−1][j−1]).
2. *0/1 knapsack in O(W) space?* — dp[w] = max(dp[w], dp[w − wt] + val), iterating w downward for each item so each item is used once.
3. *LIS in O(n log n)?* — Keep tails[k] = smallest tail of an increasing subsequence of length k+1; binary-search each new value's position.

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
- Q:: Two properties needed for DP? ;; A:: Optimal substructure and overlapping subproblems.
- Q:: Top-down vs bottom-up? ;; A:: Memoised recursion vs iterative table filling.
- Q:: LCS recurrence? ;; A:: If equal: 1 + dp[i−1][j−1]; else max(dp[i−1][j], dp[i][j−1]).
- Q:: Why iterate knapsack capacity downward? ;; A:: So each item is counted at most once.
- Q:: How do you get DP complexity? ;; A:: Number of states times cost per transition.

## You can now…
- [ ] TODO

## References
TODO
