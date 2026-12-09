---
title: "Stacks, queues and monotonic structures"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Stacks, queues and monotonic structures

> **Prereqs:** [complexity](01-complexity.md), [arrays, strings, two pointers](04-arrays-strings-two-pointers.md) · **Home of:** monotonic stacks and deques · **Used by:** [graphs](10-graphs.md) (BFS), [patterns and top problems](15-patterns-and-top-problems.md)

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
Many "for each element, find the nearest something" problems look O(n²). A stack or deque that throws away elements that can never be the answer makes them O(n).

## Mental model
A **monotonic stack** is a queue of candidates. When a new element arrives, every candidate it beats is resolved (its answer is the new element) and popped. What stays is still waiting.
```
temps: 73 74 75 71 69 72 76
stack holds indices of unresolved days (decreasing temps)
72 arrives: pops 69, 71 → their next warmer day is 72's index
76 arrives: pops 72, 75 → resolved
```

## Core concepts
**Next greater element** (decreasing stack):
```python
res = [-1] * n; st = []
for i, x in enumerate(a):
    while st and a[st[-1]] < x:
        res[st.pop()] = x
    st.append(i)
```
- Next smaller: flip the comparison (increasing stack). Previous greater: read the stack top before pushing.
- **Largest rectangle in histogram**: increasing stack; when popping height h, its width runs from the new stack top + 1 to i − 1. Add a sentinel 0 at the end.
- **Sliding window maximum** (monotonic deque): pop from the back while smaller than the new value; pop the front when it leaves the window; front is the max. O(n).
- **Parentheses**: push openers, match on closers; min-removal problems track indices.
- **Expression evaluation**: two stacks (values, operators) or convert to postfix.
- **Queue from two stacks**: amortised O(1). **Min-stack**: second stack of running minimums.
- **Containers**: Python `collections.deque`; C++ `std::stack`, `std::queue` (adapters over `std::deque`).

## In my work
Compilers use stacks for scope handling, parsing and iterative DFS over IR (to avoid recursion depth limits on huge graphs). Queues show up as worklists in passes (process ops until nothing changes) and as command and DMA queues on accelerators.

## Across the industry
| Use | Structure |
|---|---|
| Call stack, undo, DFS | stack |
| BFS, schedulers, producer–consumer | queue |
| Work-stealing schedulers (TBB, Go) | deque per worker |
| Ring buffers in drivers, DMA rings | fixed-size circular queue |

## Gotchas
- Store indices, not values, when you need widths or distances.
- Decide strict vs non-strict comparison for duplicates (affects counting problems).
- Don't use a Python list as a queue (`pop(0)` is O(n)).
- Remember the sentinel to flush the stack at the end.

## Recall
- Q:: Valid parentheses approach? ;; A:: Push openers; on a closer, check and pop the matching opener.
- Q:: Why is a monotonic stack O(n)? ;; A:: Each element is pushed and popped once.
- Q:: Implement a queue with two stacks? ;; A:: Push to an in-stack; pop from an out-stack, refilling it from the in-stack when empty (amortised O(1)).
- Q:: Min-stack trick? ;; A:: Keep a second stack of current minimums.
- Q:: Which structure does BFS use? ;; A:: A queue.

## You can now…
- [ ] Solve next greater element, daily temperatures and largest rectangle in O(n)
- [ ] Implement sliding-window maximum with a deque
- [ ] Explain why each element is pushed and popped once

## References
- LeetCode patterns: monotonic stack, sliding window maximum
- Sedgewick and Wayne, *Algorithms*, section 1.3
