---
title: "The Triton compiler"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The Triton compiler

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Triton's MLIR pipeline, layouts, Gluon

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Triton kernels are Python functions traced to **Triton IR (TTIR)**, an MLIR dialect of block-level ops.
- **TritonGPU IR (TTGIR)** attaches **layouts** (how tensor elements map to threads, warps and shared memory) and applies coalescing, pipelining and MMA lowering.
- Then LLVM IR → PTX → cubin (NVIDIA) or AMDGCN (AMD).
- Recent work: **linear layouts** (a uniform algebra for layouts) and **Gluon** (a lower-level language exposing layouts and warp specialisation).
- Compiled kernels are cached per signature and config.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does TritonGPU IR add over Triton IR?* — Explicit layouts mapping each tensor to threads, warps and shared memory, plus GPU-specific transforms such as pipelining and tensor-core lowering.
2. *Why do layouts matter in Triton?* — They decide memory coalescing, register usage and whether data must be shuffled through shared memory between operations.
3. *What is Gluon for?* — Writing kernels with explicit control over layouts and warp-level scheduling when the default compiler choices aren't enough; it lives in `triton.experimental.gluon` and its APIs still change between releases.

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
- Q:: Triton IR levels in order? ;; A:: TTIR, TTGIR, LLVM IR, PTX or AMDGCN.
- Q:: Is Triton built on MLIR? ;; A:: Yes.
- Q:: What does the pipeliner do? ;; A:: Multi-buffers loads across loop iterations (num_stages).
- Q:: Where are compiled kernels stored? ;; A:: A local cache keyed by kernel signature and config.
- Q:: What does an MMA layout describe? ;; A:: How tensor-core operands and results are distributed across threads.

## You can now…
- [ ] TODO

## References
TODO
