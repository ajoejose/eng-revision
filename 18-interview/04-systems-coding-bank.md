---
title: "Systems coding bank"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Systems coding bank

> **Prereqs:** [systems data structures](../07-dsa/14-system-data-structures.md), [compiler graph algorithms](../13-compilers/06-graph-algorithms-for-compilers.md), [CUDA patterns](../12-parallel-programming/04-cuda-patterns.md) · **Home of:** systems and domain coding practice · **Used by:** weekly drills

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

Infra, compiler and kernel teams often test practical coding: build a small component that would exist in their codebase. These problems reward clean design, correct edge cases and an awareness of performance, more than tricky algorithms. A bank of practised problems lets you answer them calmly.

## Mental model

A practical driving test rather than a written exam: you're asked to park, merge and reverse, the manoeuvres used every day, and judged on control and safety, not speed alone.

```
 for each problem: interface → invariants → simple correct version → tests → optimise
 e.g. pool allocator: alloc()/free(p); invariant: free list holds exactly the free blocks
```

**Where the analogy breaks:** interviewers often extend the problem mid-way (make it thread-safe, add stats), so design for change.

## Core concepts

### Compiler-flavoured problems
1. **Constant folding** on a toy SSA IR (map value → constant; fold ops with constant operands; iterate to fixpoint).
2. **Dead code elimination** (mark side-effecting instructions live; worklist through operands; delete unmarked).
3. **List scheduler** for a DAG with latencies and unit limits (ready list by critical path).
4. **Linear-scan register allocation** (sort intervals; active list; expire; spill furthest end).
5. **Liveness analysis** on a small CFG (backward dataflow to fixpoint).
6. **Topological order of ops with cycle detection.**

### Runtime-flavoured problems
7. **Fixed-size pool allocator** (free list) and **arena allocator** (bump pointer).
8. **LRU cache** with O(1) get/put.
9. **Thread-safe bounded queue** (mutex + condition variables), then **SPSC lock-free ring**.
10. **Rate limiter** (token bucket).
11. **Interval allocator** for buffers (assign offsets to tensors with lifetimes, minimising peak memory).

### Kernel-flavoured problems
12. **Tiled matmul** in C++ (correct for any size), then discuss vectorisation.
13. **Parallel reduction / softmax** in CUDA or Triton.
14. **Transpose** with shared-memory tiles.

### How to practise
45-minute timer; write the interface first; state invariants; implement the simplest correct version; test edge cases; then optimise and discuss concurrency or performance extensions. Do one per week alongside DSA practice.

### Running example: interval buffer allocator (memory planning)
Input: tensors with sizes and [start, end) lifetimes. Sort by size descending (or by start), place each at the lowest offset that doesn't overlap any already-placed tensor whose lifetime overlaps; output offsets and peak memory. This is the core of ML compiler memory planning and a strong interview problem for compiler/runtime roles.

### 🔬 P2: Harder extensions
Make the allocator thread-safe, add fragmentation statistics, implement a slab allocator, or extend the scheduler to VLIW slot packing with modulo scheduling.

## In my work

Prompts:
- Which of these problems come up in your work, and can you explain a real version of one without confidential details?
- Implement the interval buffer allocator and test it on a small transformer block's tensor lifetimes.

## Across the industry

| Role | Likely problems |
|---|---|
| Compiler engineer | IR passes, scheduling, register/buffer allocation |
| Runtime / infra | allocators, queues, caches, rate limiters |
| Kernel engineer | tiled matmul, reductions, softmax, transpose |

## Gotchas

- **Skipping invariants**, leading to subtle bugs.
- **Premature lock-free designs** when a mutex is fine.
- **Ignoring edge cases** (zero-size allocations, full queues, empty graphs).

## Recall
- Q:: Key structure for list scheduling? ;; A:: A ready list prioritised by critical path.
- Q:: What makes an SPSC queue lock-free? ;; A:: Separate head and tail indices with acquire/release atomics.
- Q:: How do you test a systems component in an interview? ;; A:: A few targeted cases including edge cases (empty, full, wraparound).
- Q:: Constant folding outline? ;; A:: Evaluate instructions whose operands are constants and replace uses, iterating to a fixpoint.
- Q:: Arena allocator property? ;; A:: Bump-pointer allocation with all memory freed at once.

## You can now…
- [ ] Implement the compiler-flavoured problems (folding, DCE, scheduling, register allocation).
- [ ] Implement the runtime-flavoured problems (pool, LRU, queues, buffer allocator).
- [ ] Implement the kernel-flavoured problems (tiled matmul, reduction, transpose).
- [ ] Present invariants and extensions clearly under time limits.

## References
- Cooper & Torczon, *Engineering a Compiler* (algorithms for passes and allocation).
- A. Williams, *C++ Concurrency in Action* (queues).
- TensorFlow Lite / XLA memory planning notes (greedy by size).
