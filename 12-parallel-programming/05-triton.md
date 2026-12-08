---
title: "Triton"
tier: core
crash: 72h
roles: [kernel, compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Triton

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** block programming model, masks, autotune, softmax, GEMM, FlashAttention forward

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Triton is a Python DSL where each **program instance** works on a **block** (tile) of data, not one thread. You write tile math; the compiler maps it to warps and threads.
- Core API: `tl.program_id` to find your tile, `tl.arange` for offsets, `tl.load` / `tl.store` with **masks** for out-of-range elements, `tl.dot` for tensor-core matmul.
- The compiler handles coalescing, shared-memory staging, software pipelining (`num_stages`) and warp count (`num_warps`).
- `@triton.autotune` tries several block sizes and settings and caches the fastest per input shape.
- Pipeline: Python → Triton IR → TritonGPU IR (with layouts) → LLVM IR → PTX (NVIDIA) or AMDGCN (AMD); it's built on MLIR.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Triton vs CUDA: what's the main difference?* — CUDA programs individual threads and you manage shared memory and synchronisation. Triton programs whole tiles; the compiler handles thread mapping, shared memory and pipelining, so a kernel is shorter at a small performance cost.
2. *Why do Triton loads need masks?* — Tiles have fixed power-of-two sizes; masks stop out-of-bounds lanes from reading or writing when the tensor size isn't a multiple of the block.
3. *What do num_warps and num_stages control?* — num_warps: how many warps run one program instance. num_stages: how many loop iterations the compiler pipelines ahead (multi-buffered loads).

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
- Q:: What does tl.program_id(axis) return? ;; A:: The index of the current program instance along that grid axis, used to pick which tile to process.
- Q:: What does tl.dot lower to? ;; A:: Tensor-core MMA instructions on supported GPUs (e.g. mma/wgmma on NVIDIA, MFMA on AMD).
- Q:: How does a Triton softmax handle a row? ;; A:: One program loads a whole row as a block (masked), subtracts the max, exponentiates, divides by the sum and stores: one pass over memory.
- Q:: What does @triton.autotune do? ;; A:: Benchmarks a list of configurations (block sizes, num_warps, num_stages) per key such as input shape and caches the best.
- Q:: Name Triton's main IR levels. ;; A:: Triton IR (TTIR), TritonGPU IR (TTGIR, with layouts), LLVM IR, then PTX or AMDGCN.

## You can now…
- [ ] TODO

## References
TODO
