---
title: "HIP and ROCm"
tier: brief
crash: 4w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# HIP and ROCm

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** CUDA ↔ HIP mapping, wave64, LDS, rocprof

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **HIP** is AMD's CUDA-like C++ API; most CUDA code ports by renaming (`cuda*` → `hip*`), with `hipify` tools.
- AMD terms: wavefront (64 lanes on CDNA, 32 on RDNA) for warp, LDS for shared memory, CU for SM, MFMA instructions for matrix cores.
- Wave64 changes warp-level code: shuffles, ballots and reduction steps assume 64 lanes.
- ROCm libraries: rocBLAS/hipBLASLt, MIOpen, Composable Kernel, RCCL; Triton also targets AMD GPUs.
- Profiling: rocprof, Omniperf; debugging: rocgdb.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What breaks when porting warp-level CUDA code to AMD CDNA?* — Hard-coded 32-lane assumptions: shuffle offsets, ballot masks and reduction step counts must handle 64-lane wavefronts.
2. *How do you port CUDA to HIP?* — Run hipify, replace cuda* calls with hip*, fix warp-size assumptions and library calls, then tune for AMD.
3. *AMD's equivalent of CUTLASS?* — Composable Kernel (CK).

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
- Q:: Wavefront size on CDNA? ;; A:: 64.
- Q:: AMD name for shared memory? ;; A:: LDS (local data share).
- Q:: Matrix instructions on AMD GPUs? ;; A:: MFMA.
- Q:: Collective library on AMD? ;; A:: RCCL.
- Q:: AMD GPU profiler? ;; A:: rocprof (Omniperf).

## You can now…
- [ ] TODO

## References
TODO
