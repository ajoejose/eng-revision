---
title: "Complexity"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Complexity

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Big-O, amortised analysis, master theorem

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
- Q:: Binary search complexity? ;; A:: O(log n).
- Q:: Building a heap from n elements? ;; A:: O(n).
- Q:: Hash map lookup average and worst case? ;; A:: O(1) average, O(n) worst.
- Q:: Master theorem case for T(n) = 2T(n/2) + n? ;; A:: O(n log n).
- Q:: Space complexity of recursive DFS? ;; A:: O(depth), up to O(n).

## You can now…
- [ ] TODO

## References
TODO
