---
title: "Arrays, strings, two pointers and sliding window"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Arrays, strings, two pointers and sliding window

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** two pointers, sliding window, prefix sums

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Two pointers**: on a sorted array, or from both ends, move one pointer per step based on a comparison: O(n) instead of O(n²).
- **Sliding window**: for contiguous subarrays or substrings with a condition that stays valid as the window shrinks: expand the right end, shrink the left until valid, record the answer.
- **Prefix sums**: precompute `pre[i] = a[0] + … + a[i-1]`; any range sum is `pre[r] − pre[l]` in O(1).
- Prefix sums + a hash map count subarrays with a given sum, and work with negative numbers, where a sliding window fails.
- Signals: "contiguous", "longest/shortest subarray with…", "pair that sums to…" in sorted input, "in-place".

**Must-know numbers and formulas**
- Two pointers and sliding window: O(n) time, O(1) or O(alphabet) space.
- Prefix + hash map: O(n) time, O(n) space.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Longest substring without repeating characters?* — Sliding window with a map from character to last index; when you see a repeat inside the window, move left past its previous index. O(n).
2. *Number of subarrays summing to k, with negative numbers?* — Running prefix sum s and a hash map of counts of earlier prefix sums; add count[s − k] at each step. Sliding window doesn't work because the sum isn't monotone.
3. *Container with most water?* — Pointers at both ends; area = min(h[l], h[r]) × (r − l); move the shorter side inward, because moving the taller one can't increase the area. O(n).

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
- Q:: When does a sliding window apply? ;; A:: Contiguous ranges where the validity condition is monotone: if a window is invalid, every larger window containing it is invalid too (e.g. non-negative values, at-most-k distinct).
- Q:: What's the range-sum formula with prefix sums? ;; A:: sum(a[l..r−1]) = pre[r] − pre[l], with pre[0] = 0.
- Q:: Two-sum on a sorted array in O(1) space? ;; A:: Pointers at both ends: if the sum is too small move left up, too big move right down.
- Q:: Why does the window fail for subarray-sum-equals-k with negatives? ;; A:: Shrinking or growing the window doesn't change the sum monotonically, so you can't decide which pointer to move.
- Q:: How do you remove duplicates from a sorted array in place? ;; A:: A slow write pointer and a fast read pointer; copy a[fast] to a[slow] when it differs from the last written value.
- Q:: Minimum window substring complexity? ;; A:: O(n + m) with a sliding window and character counts.

## You can now…
- [ ] TODO

## References
TODO
