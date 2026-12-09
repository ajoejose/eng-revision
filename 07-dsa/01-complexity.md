---
title: "Complexity"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Complexity

> **Prereqs:** none · **Home of:** Big-O and recurrences · **Used by:** every DSA page, [performance models](../02-computer-architecture/10-performance-models.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Big-O describes how time or space grows with input size n, ignoring constants: O(1) < O(log n) < O(n) < O(n log n) < O(n²) < O(2ⁿ).
- **Amortised** cost averages over a sequence (vector push_back is O(1) amortised).
- Recurrences: the **master theorem** solves T(n) = aT(n/b) + f(n) (merge sort: O(n log n); binary search: O(log n)).
- Constants still matter in practice: cache behaviour often beats asymptotics for small n.
- Use constraints to pick the target complexity before designing.

**Must-know numbers and formulas**
- ~10⁸ simple operations per second as a rough budget.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Complexity of merge sort and why?* — T(n) = 2T(n/2) + O(n) → O(n log n): log n levels, O(n) work per level.
2. *What is amortised analysis?* — Bounding the average cost per operation over a worst-case sequence, e.g. occasional O(n) reallocations spread over n O(1) pushes.
3. *When can an O(n²) algorithm beat O(n log n)?* — For small n, thanks to smaller constants and better cache behaviour (e.g. insertion sort inside introsort).

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Before writing code you need to know whether an approach can finish in time. Complexity turns input constraints into a target ("n = 10⁵ means O(n log n) at most") and is the vocabulary for comparing designs.

## Mental model
Count how many times the innermost work runs as n grows, keep the dominant term, drop constants. Then check against the budget of about 10⁸ simple operations per second.

| n up to | Target |
|---|---|
| 10–12 | O(n!) |
| 20–25 | O(2ⁿ) |
| 500 | O(n³) |
| 5,000 | O(n²) |
| 10⁵–10⁶ | O(n log n) |
| 10⁸ | O(n) |
| larger | O(log n) or O(1) |

## Core concepts
- **Big-O** (upper bound), **Ω** (lower bound), **Θ** (tight). In interviews "O" usually means tight worst case.
- **Amortised**: `vector::push_back` doubles capacity, so n pushes copy at most 1 + 2 + 4 + … < 2n elements → O(1) each on average.
- **Master theorem** for T(n) = a·T(n/b) + f(n), compare f(n) with n^(log_b a):
  - f smaller → T = Θ(n^(log_b a)) (e.g. T = 2T(n/2) + 1 → O(n))
  - equal → T = Θ(n^(log_b a) · log n) (merge sort → O(n log n); binary search → O(log n))
  - f larger → T = Θ(f(n)) (e.g. T = 2T(n/2) + n² → O(n²))
- **Common costs**: sort O(n log n); heap push/pop O(log n), heapify O(n); BST balanced O(log n); BFS/DFS O(V + E); DP = states × transitions.
- **Space**: recursion uses O(depth) stack; count auxiliary arrays.

## In my work
The same reasoning sizes compiler passes: a pass that's O(n²) in the number of ops is fine for a 50-op kernel and painful for a 100,000-op LLM graph. For kernels, the "complexity" that matters is FLOPs and bytes moved, the inputs to the [roofline](../02-computer-architecture/10-performance-models.md).

## Across the industry
| Context | Complexity in practice |
|---|---|
| Interviews | asymptotic worst case |
| Compilers | asymptotics in IR size; quadratic passes get rewritten |
| HPC kernels | FLOPs, bytes, arithmetic intensity |
| Databases | I/O complexity (block transfers) |

## Gotchas
- Hidden loops: `string +=` in a loop, `list.pop(0)`, `in` on a list, slicing copies.
- O(1) hash operations are average; say so.
- For small n, constants and cache effects dominate (insertion sort for n < 16 inside introsort).
- Two independent inputs need two variables: O(n + m), not O(n).

## Recall
- Q:: Binary search complexity? ;; A:: O(log n).
- Q:: Building a heap from n elements? ;; A:: O(n).
- Q:: Hash map lookup average and worst case? ;; A:: O(1) average, O(n) worst.
- Q:: Master theorem case for T(n) = 2T(n/2) + n? ;; A:: O(n log n).
- Q:: Space complexity of recursive DFS? ;; A:: O(depth), up to O(n).

## You can now…
- [ ] Turn a constraint into a target complexity in seconds
- [ ] Solve recurrences with the master theorem
- [ ] Explain amortised O(1) for dynamic arrays

## References
- CLRS chapters 3–4
- Skiena, *The Algorithm Design Manual*, chapter 2
