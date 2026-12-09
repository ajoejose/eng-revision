---
title: "Arrays, strings, two pointers and sliding window"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Arrays, strings, two pointers and sliding window

> **Prereqs:** [complexity](01-complexity.md), [hashing](05-hashing.md) · **Home of:** two pointers, sliding window, prefix sums · **Used by:** [patterns and top problems](15-patterns-and-top-problems.md)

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

Array and string problems are the most common coding-round questions, and most of them reduce to three linear-time techniques: two pointers, sliding window and prefix sums. Recognising which one applies turns an O(n²) brute force into O(n) in a few minutes.

## Mental model

Two pointers: two people walking toward each other along a sorted line, each step moving whoever can improve the answer. Sliding window: a caterpillar crawling along the array, stretching its head forward and pulling its tail in when the window breaks a rule. Prefix sums: a running total written on every fence post so any stretch's sum is a subtraction.

```
 sliding window (longest substring without repeats):
   s = a b c a b c b b
       L     R            window "abc", next 'a' repeats → move L past previous 'a'
         L     R          window "bca"
```

**Where the analogy breaks:** the window only works when shrinking can restore validity; with negative numbers in sums, it can't, so prefix sums + hashing take over.

## Core concepts

### 1. Two pointers
- **Opposite ends** on sorted data: pair sums, container with most water, valid palindrome.
- **Same direction (fast/slow):** remove duplicates in place, partition (Dutch national flag), merge sorted arrays.

### 2. Sliding window
Template: expand `right`; while the window is invalid, shrink `left`; record the answer. Works when validity is monotone (a valid window's sub-windows stay valid, or an invalid window's super-windows stay invalid): non-negative sums, at most k distinct characters, no repeats. Fixed-size windows slide both ends together.

### 3. Prefix sums
`pre[i+1] = pre[i] + a[i]`; sum of `a[l..r-1]` = `pre[r] - pre[l]`. Count subarrays with sum k by storing counts of earlier prefix sums in a hash map (handles negatives). 2D prefix sums give rectangle sums in O(1).

### 4. Recognition signals
"Contiguous subarray/substring", "longest/shortest with a condition" → window. "Sorted input, find pair/triple" → two pointers. "Sum of a range", "subarray sum equals k" → prefix sums (+ hash map).

### Running example
```cpp
int longestUnique(const std::string& s) {
  std::array<int, 256> last; last.fill(-1);
  int best = 0;
  for (int left = 0, right = 0; right < (int)s.size(); ++right) {
    unsigned char c = s[right];
    if (last[c] >= left) left = last[c] + 1;    // shrink past the previous occurrence
    last[c] = right;
    best = std::max(best, right - left + 1);
  }
  return best;
}
```
O(n) time, O(alphabet) space; test with "", "a", "abba", "pwwkew".

### 🔬 P2: Harder variants
Minimum window substring (counts of needed characters), sliding-window maximum with a monotonic deque, at-most-k → exactly-k via subtraction, and 3-sum with duplicate skipping.

## In my work

Prompts:
- Where do sliding windows appear in kernels (convolution windows, streaming buffers)?
- How does a prefix sum relate to the GPU scan pattern?

## Across the industry

| Problem | Technique | Complexity |
|---|---|---|
| Two-sum (sorted) | opposite pointers | O(n) |
| Longest substring without repeats | sliding window | O(n) |
| Subarray sum equals k | prefix sum + hash map | O(n) |
| Minimum window substring | sliding window + counts | O(n + m) |

## Gotchas

- **Window with negative numbers** (use prefix sums).
- **Off-by-one** in window length (`right - left + 1`).
- **Forgetting `pre[0] = 0`** (subarrays starting at index 0).

## Recall
- Q:: When does a sliding window apply? ;; A:: Contiguous ranges where the validity condition is monotone: if a window is invalid, every larger window containing it is invalid too (e.g. non-negative values, at-most-k distinct).
- Q:: What's the range-sum formula with prefix sums? ;; A:: sum(a[l..r−1]) = pre[r] − pre[l], with pre[0] = 0.
- Q:: Two-sum on a sorted array in O(1) space? ;; A:: Pointers at both ends: if the sum is too small move left up, too big move right down.
- Q:: Why does the window fail for subarray-sum-equals-k with negatives? ;; A:: Shrinking or growing the window doesn't change the sum monotonically, so you can't decide which pointer to move.
- Q:: How do you remove duplicates from a sorted array in place? ;; A:: A slow write pointer and a fast read pointer; copy a[fast] to a[slow] when it differs from the last written value.
- Q:: Minimum window substring complexity? ;; A:: O(n + m) with a sliding window and character counts.

## You can now…
- [ ] Apply opposite and same-direction two pointers.
- [ ] Write the sliding-window template and say when it applies.
- [ ] Use prefix sums with a hash map for subarray-sum problems.
- [ ] Recognise which technique a problem needs from its wording.

## References
- LeetCode patterns: two pointers, sliding window, prefix sum (study lists).
- S. Skiena, *The Algorithm Design Manual*.
- NeetCode roadmap (arrays and hashing, two pointers, sliding window).
