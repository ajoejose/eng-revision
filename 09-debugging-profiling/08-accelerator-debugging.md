---
title: "Debugging accelerators"
tier: core
crash: 4w
roles: [kernel, runtime]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Debugging accelerators

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** read after 11 and 12: AIE simulator and event trace, cuda-gdb, Nsight Systems and Compute, rocgdb, rocprof

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Read after [11 Accelerators](../11-accelerators/README.md) and [12 Parallel programming](../12-parallel-programming/README.md).
- GPUs: `compute-sanitizer` for memory errors and races, `cuda-gdb` to step kernels, **Nsight Systems** for timelines (launches, copies, overlap), **Nsight Compute** for per-kernel metrics (throughput, stalls, occupancy).
- AMD GPUs: `rocgdb`, `rocprof` / Omniperf.
- AI Engine: simulators (functional and cycle-approximate), **event trace** of cores, DMAs and locks, and checking for lock deadlocks and DMA descriptor errors.
- Always compare against a CPU reference with tolerances to locate numerical bugs, tile by tile.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Nsight Systems vs Nsight Compute?* — Systems shows the whole application timeline (CPU, kernels, copies, gaps); Compute profiles individual kernels in depth (memory throughput, warp stalls, occupancy).
2. *A kernel gives wrong results only for some sizes. How do you debug?* — Compare against a reference per tile, test edge sizes (non-multiples of the block), check masking and bounds, and run compute-sanitizer for out-of-bounds or races.
3. *An AIE design hangs. What do you check?* — Lock acquire/release pairing between producers and consumers, DMA buffer descriptor lengths and chaining, and event traces showing which core or DMA is stalled.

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
- Q:: Tool for CUDA memory errors? ;; A:: compute-sanitizer.
- Q:: What does Nsight Systems show? ;; A:: A timeline of CPU activity, kernel launches and memory copies.
- Q:: AMD GPU debugger? ;; A:: rocgdb.
- Q:: Common cause of AIE hangs? ;; A:: Mismatched lock acquire/release or DMA descriptor errors.
- Q:: How do you find a numerically wrong tile? ;; A:: Compare each output tile against a reference with tolerances.

## You can now…
- [ ] TODO

## References
TODO
