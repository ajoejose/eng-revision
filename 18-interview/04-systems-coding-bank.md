---
title: "Systems coding bank"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Systems coding bank

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** toy DCE, list scheduler, linear-scan allocator, pool allocator, LRU, thread-safe queue

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Systems rounds ask you to build small, real components in 45 minutes with clean, correct code.
- Compiler flavour: constant folding or DCE on a toy IR, a list scheduler for a DAG, linear-scan register allocation, a tiny expression parser.
- Runtime flavour: a memory pool or arena allocator, an LRU cache, a thread-safe or lock-free SPSC queue, a ring buffer.
- Kernel flavour: a tiled matmul, a reduction, softmax, a transpose (CPU or CUDA/Triton).
- Approach: clarify the interface, state invariants, write the simple correct version, test, then optimise.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Implement DCE on a toy SSA IR: outline.* — Mark instructions with side effects as live; work backwards adding the definitions of operands of live instructions (worklist); delete unmarked instructions.
2. *Implement linear-scan register allocation: outline.* — Sort live intervals by start; keep an active list sorted by end; expire finished intervals; assign a free register or spill the interval ending last.
3. *Implement a fixed-size pool allocator: outline.* — One big buffer split into equal blocks; a free list threaded through free blocks; allocate pops the head, free pushes back; O(1) and no fragmentation.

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
- Q:: Key structure for list scheduling? ;; A:: A ready list prioritised by critical path.
- Q:: What makes an SPSC queue lock-free? ;; A:: Separate head and tail indices with acquire/release atomics.
- Q:: How do you test a systems component in an interview? ;; A:: A few targeted cases including edge cases (empty, full, wraparound).
- Q:: Constant folding outline? ;; A:: Evaluate instructions whose operands are constants and replace uses, iterating to a fixpoint.
- Q:: Arena allocator property? ;; A:: Bump-pointer allocation with all memory freed at once.

## You can now…
- [ ] TODO

## References
TODO
