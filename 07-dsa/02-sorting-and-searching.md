---
title: "Sorting and searching"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Sorting and searching

> **Prereqs:** [complexity](01-complexity.md) · **Home of:** sorts and binary search · **Used by:** [greedy and intervals](12-greedy-and-intervals.md), [trees and heaps](08-trees-and-heaps.md)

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
Sorting turns many problems into easy scans (duplicates, intervals, two pointers). Binary search is the standard O(log n) tool, and "binary search on the answer" solves optimisation problems that don't look like search at all.

## Mental model
Binary search keeps an **invariant**: the answer is always inside [lo, hi). Each step halves the range while keeping the invariant true.
```
predicate:  F F F F T T T      find first T
            lo          hi
mid = lo + (hi - lo) // 2; if pred(mid): hi = mid else: lo = mid + 1
```

## Core concepts
| Sort | Time | Space | Stable | Note |
|---|---|---|---|---|
| Quicksort | O(n log n) avg, O(n²) worst | O(log n) | no | fastest in practice |
| Merge sort | O(n log n) | O(n) | yes | lists, external sort |
| Heapsort | O(n log n) | O(1) | no | worst-case guarantee |
| Insertion | O(n²) | O(1) | yes | small or nearly sorted |
| Counting / radix | O(n + k) / O(d(n + k)) | O(n + k) | yes | integer keys |

- `std::sort` = introsort (quicksort, falls back to heapsort, insertion sort for small ranges); `std::stable_sort` = merge sort; Python `sorted` = Timsort (stable).
- **First true / lower_bound template:**
```python
def first_true(lo, hi, pred):      # search in [lo, hi)
    while lo < hi:
        mid = lo + (hi - lo) // 2
        if pred(mid): hi = mid
        else: lo = mid + 1
    return lo                       # hi if none
```
- `lower_bound` = first ≥ x; `upper_bound` = first > x; count of x = their difference.
- **Binary search on the answer**: minimum capacity to ship in D days, Koko bananas, split array largest sum: the predicate "feasible with value v" is monotone in v.
- **Rotated sorted array**: one half is always sorted; decide which side holds the target.
- **Quickselect**: partition, recurse into one side: O(n) average for k-th element (`std::nth_element`).

## In my work
Tile-size and buffer-size searches are often binary searches on the answer: "largest tile that fits local memory" is monotone. Sorting also appears in schedulers (order ops by priority) and in top-k kernels for LLM sampling.

## Across the industry
| Context | Choice |
|---|---|
| GPU sorting | radix sort (CUB, Thrust) |
| Top-k on GPU/NPU | partial sort, bitonic networks, or radix select |
| Databases | external merge sort |

## Gotchas
- Infinite loops from `lo = mid` with `mid` rounding down; use the template.
- Overflow in `(lo + hi) / 2` in C++ with large ints.
- Quicksort worst case on sorted input with a fixed pivot; use random or median-of-three.
- Comparator must be a strict weak ordering (`<`, not `<=`), or `std::sort` is UB.

## Recall
- Q:: lower_bound returns? ;; A:: The first position whose element is not less than the value.
- Q:: When is counting sort good? ;; A:: Integer keys in a small range.
- Q:: Quickselect average complexity? ;; A:: O(n).
- Q:: Why is merge sort used for linked lists? ;; A:: It needs no random access and can merge in O(1) extra space.
- Q:: Safe midpoint formula? ;; A:: lo + (hi − lo) / 2.

## You can now…
- [ ] Write first-true binary search without off-by-one errors
- [ ] Recognise binary search on the answer
- [ ] Compare sorts by time, space and stability

## References
- CLRS chapters 6–8
- cppreference: std::sort, std::lower_bound
- Jon Bentley, *Programming Pearls*, column 4
