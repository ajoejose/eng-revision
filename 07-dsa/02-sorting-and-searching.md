---
title: "Sorting and searching"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Sorting and searching

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** comparison sorts, counting/radix, binary search, binary search on the answer

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Comparison sorts can't beat O(n log n); **quicksort** (fast in practice, O(n²) worst), **merge sort** (stable, O(n) extra space), **heapsort** (in place). `std::sort` is introsort.
- Non-comparison sorts: **counting sort** and **radix sort** run in O(n + k) for small integer keys.
- **Binary search** on sorted data: O(log n); get the boundaries right with half-open ranges or lower_bound/upper_bound.
- **Binary search on the answer**: if feasibility is monotone in x (e.g. 'can we finish in time x?'), search x.
- Quickselect finds the k-th element in O(n) average.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Stable vs unstable sort?* — Stable keeps equal elements in their original order (merge sort, std::stable_sort); quicksort and heapsort aren't.
2. *Explain binary search on the answer with an example.* — Minimum ship capacity to deliver packages in D days: feasibility is monotone in capacity, so binary search capacity between max(weight) and sum(weights), checking each with a greedy pass.
3. *How does std::sort avoid quicksort's worst case?* — Introsort switches to heapsort when recursion gets too deep, and uses insertion sort for small ranges.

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
- Q:: lower_bound returns? ;; A:: The first position whose element is not less than the value.
- Q:: When is counting sort good? ;; A:: Integer keys in a small range.
- Q:: Quickselect average complexity? ;; A:: O(n).
- Q:: Why is merge sort used for linked lists? ;; A:: It needs no random access and can merge in O(1) extra space.
- Q:: Safe midpoint formula? ;; A:: lo + (hi − lo) / 2.

## You can now…
- [ ] TODO

## References
TODO
