---
title: "Stacks, queues and monotonic structures"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Stacks, queues and monotonic structures

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** monotonic stack and queue, deque, parentheses problems

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Stack (LIFO): matching brackets, undo, DFS, expression evaluation. Queue (FIFO): BFS, buffering.
- **Monotonic stack** keeps elements in increasing or decreasing order: next greater/smaller element, largest rectangle in histogram, daily temperatures in O(n).
- **Monotonic deque** gives sliding-window maximum in O(n).
- A deque supports both ends in O(1).
- Each element is pushed and popped at most once, which is why these run in linear time.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Next greater element for every index?* — Scan with a stack of indices whose next greater isn't found; pop while the current value is greater, assigning it as their answer.
2. *Sliding window maximum in O(n)?* — Deque of indices with decreasing values; pop smaller ones from the back, drop the front when it leaves the window; front is the max.
3. *Largest rectangle in a histogram?* — Monotonic increasing stack; when a bar is popped, its rectangle extends between the new top and the current index.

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
- Q:: Valid parentheses approach? ;; A:: Push openers; on a closer, check and pop the matching opener.
- Q:: Why is a monotonic stack O(n)? ;; A:: Each element is pushed and popped once.
- Q:: Implement a queue with two stacks? ;; A:: Push to an in-stack; pop from an out-stack, refilling it from the in-stack when empty (amortised O(1)).
- Q:: Min-stack trick? ;; A:: Keep a second stack of current minimums.
- Q:: Which structure does BFS use? ;; A:: A queue.

## You can now…
- [ ] TODO

## References
TODO
