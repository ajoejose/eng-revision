---
title: "Dynamic programming"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dynamic programming

> **Prereqs:** [recursion and backtracking](03-recursion-and-backtracking.md) · **Home of:** dynamic programming · **Used by:** [patterns](15-patterns-and-top-problems.md); compiler uses: instruction selection (tree DP), optimal tiling searches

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

Many optimisation and counting problems have exponentially many choices but only polynomially many distinct subproblems. Dynamic programming solves each subproblem once and reuses it. DP problems are common in interviews and feared, but they follow a fixed recipe; compilers also use DP (optimal tree tiling in instruction selection, sequence alignment of schedules).

## Mental model

Filling in a table where each cell's answer depends only on cells already filled. Once you know what a cell means (the state) and how to compute it from earlier cells (the transition), the rest is bookkeeping.

```
 edit distance dp[i][j] = edits to turn a[0..i) into b[0..j)
        ""  b   e   d
    ""   0  1   2   3
    b    1  0   1   2       dp[i][j] = dp[i-1][j-1]                       if a[i-1] == b[j-1]
    a    2  1   1   2                = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1]) otherwise
    d    3  2   2   1   ← answer
```

**Where the analogy breaks:** the hard part isn't filling the table; it's choosing a state that captures everything the future depends on.

## Core concepts

### 1. When DP applies
Optimal substructure (an optimal solution contains optimal solutions to subproblems) and overlapping subproblems (the same subproblems recur). If subproblems don't overlap, it's divide and conquer; if a local choice is always safe, greedy may suffice.

### 2. The recipe
1. **State:** what parameters identify a subproblem (index, remaining capacity, last choice…).
2. **Transition:** how a state's value comes from smaller states.
3. **Base cases.**
4. **Order:** top-down memoised recursion or bottom-up tables in dependency order.
5. **Answer location** and **space optimisation** (keep only needed rows).

### 3. Families
1D (climbing stairs, house robber, decode ways), 2D grids (unique paths, minimum path sum), knapsack (0/1: iterate capacity downward; unbounded: upward), sequences (LIS, LCS, edit distance), intervals (matrix-chain order, burst balloons), bitmask (TSP for n ≤ 20), trees (house robber III), and state machines (stock buy/sell with cooldown).

### 4. Complexity
Number of states × cost per transition. Edit distance: O(n·m) states × O(1) = O(n·m).

### Running example: matrix-chain order (connects to the GEMM thread)
Multiplying A₁·A₂·…·Aₙ: the order changes FLOPs dramatically. dp[i][j] = min over k of dp[i][k] + dp[k+1][j] + rows(i)·cols(k)·cols(j). For shapes 10×100, 100×5, 5×50: (A₁A₂)A₃ costs 5,000 + 2,500 = 7,500 multiplies; A₁(A₂A₃) costs 25,000 + 50,000 = 75,000. Graph compilers make the same choice for chained matmuls (and einsum contraction order).

### 🔬 P2: Advanced DP
Digit DP, DP on DAGs, convex hull trick and divide-and-conquer optimisation, Knuth optimisation for interval DP, and profile/broken-profile DP.

## In my work

Prompts:
- Where could DP choose tile sizes or loop orders under a cost model, and why do compilers usually use heuristics or search instead?
- How does einsum contraction-order optimisation relate to matrix-chain DP?

## Across the industry

| Problem | State | Complexity |
|---|---|---|
| LIS | dp[i] = LIS ending at i (or tails array) | O(n²) or O(n log n) |
| LCS / edit distance | dp[i][j] over prefixes | O(n·m) |
| 0/1 knapsack | dp[w] over items | O(n·W) |
| Matrix chain | dp[i][j] over intervals | O(n³) |

## Gotchas

- **Iterating knapsack capacity upward for 0/1** (reuses items).
- **States that miss information** (e.g. whether the previous house was robbed).
- **Recursion without memoisation** (exponential).

## Recall
- Q:: Two properties needed for DP? ;; A:: Optimal substructure and overlapping subproblems.
- Q:: Top-down vs bottom-up? ;; A:: Memoised recursion vs iterative table filling.
- Q:: LCS recurrence? ;; A:: If equal: 1 + dp[i−1][j−1]; else max(dp[i−1][j], dp[i][j−1]).
- Q:: Why iterate knapsack capacity downward? ;; A:: So each item is counted at most once.
- Q:: How do you get DP complexity? ;; A:: Number of states times cost per transition.

## You can now…
- [ ] Decide whether a problem needs DP, greedy or divide and conquer.
- [ ] Apply the state → transition → base → order recipe.
- [ ] Solve the main DP families including knapsack, LIS, LCS and edit distance.
- [ ] Solve matrix-chain order and relate it to matmul chains.

## References
- Cormen et al., *Introduction to Algorithms*, chapter 14 (dynamic programming).
- J. Erickson, *Algorithms* (free online), dynamic programming chapter.
- NeetCode roadmap: 1-D and 2-D dynamic programming.
