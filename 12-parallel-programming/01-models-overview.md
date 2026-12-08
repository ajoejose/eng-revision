---
title: "Parallel programming models"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Parallel programming models

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** what a compute kernel is (vs the OS kernel), SIMD vs SIMT vs dataflow vs threads

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **compute kernel** is a function launched to run on many data elements on an accelerator; don't confuse it with the **OS kernel**.
- **Threads** (CPU): few, heavy, independent; synchronise with locks and atomics.
- **SIMD**: one instruction, many lanes in a vector register; **SIMT** (GPU): many threads grouped into warps that execute together but can diverge.
- **Dataflow** (AIE, FPGA): kernels connected by streams or buffers, running concurrently as data arrives.
- Higher-level models (OpenMP, Triton, SYCL, IRON) hide some details; performance still depends on understanding the model underneath.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *SIMD vs SIMT?* — SIMD: the programmer or compiler uses explicit vector instructions and registers. SIMT: you write scalar per-thread code and the hardware groups threads into warps that execute in lockstep.
2. *What is a compute kernel?* — A function launched over a grid of work items on an accelerator, as opposed to the operating-system kernel.
3. *How does a dataflow model differ from SIMT?* — Different kernels run concurrently on different hardware and pass data through streams or FIFOs, instead of one kernel running on all units at once.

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
- Q:: Model used by AIE graphs? ;; A:: Dataflow.
- Q:: What is warp divergence? ;; A:: Threads in one warp following different branches, executed one after another.
- Q:: CPU directive-based parallel model? ;; A:: OpenMP.
- Q:: Main CPU thread synchronisation tools? ;; A:: Mutexes, condition variables, atomics.
- Q:: What does Triton abstract away? ;; A:: Individual threads: you program blocks.

## You can now…
- [ ] TODO

## References
TODO
