---
title: "Linked lists"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linked lists

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** reversal, fast/slow pointers, merging

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Linked lists give O(1) insert/delete at a known node but O(n) access and poor cache locality.
- **Reverse** in place with three pointers (prev, cur, next).
- **Fast/slow pointers** find the middle, detect cycles (Floyd) and find the cycle start.
- A **dummy head** node simplifies edge cases when the head may change.
- Merging sorted lists is the core of merge sort on lists and of k-way merges (with a heap).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Detect a cycle and find its start?* — Floyd: slow moves 1, fast moves 2; if they meet there's a cycle. Reset one pointer to head and move both by 1; they meet at the cycle start.
2. *Reverse a linked list iteratively?* — prev = null; while cur: next = cur.next; cur.next = prev; prev = cur; cur = next; return prev.
3. *Merge k sorted lists efficiently?* — A min-heap of the current heads: O(N log k).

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
- Q:: How do you find the middle of a list? ;; A:: Fast/slow pointers: when fast reaches the end, slow is at the middle.
- Q:: Why use a dummy head? ;; A:: Uniform handling when the head is removed or inserted.
- Q:: Remove the n-th node from the end in one pass? ;; A:: Advance a lead pointer n steps, then move both until the lead reaches the end.
- Q:: Why are linked lists slow in practice? ;; A:: Pointer chasing defeats caches and prefetching.
- Q:: Time to merge two sorted lists? ;; A:: O(m + n).

## You can now…
- [ ] TODO

## References
TODO
