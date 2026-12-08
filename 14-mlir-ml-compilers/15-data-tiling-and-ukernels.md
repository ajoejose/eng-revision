---
title: "Data tiling and microkernels"
tier: brief
crash: none
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Data tiling and microkernels

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** linalg.pack/unpack, encodings, microkernels in IREE

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Data tiling** changes a tensor's layout into tiles matching the hardware (e.g. packing a matrix into 16×16 blocks) so inner loops read contiguous tiles.
- MLIR `linalg.pack` / `linalg.unpack` (formerly tensor.pack) express these relayouts; IREE's **encodings** let the compiler pick layouts late per target.
- **Microkernels** (ukernels) are hand-optimised inner routines (like BLAS micro-kernels) called by generated code for the hot loop.
- Packing costs a pass over memory, so it pays off when the packed data is reused (weights, big GEMMs).
- Constant weights can be packed at compile time.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why pack data before a GEMM?* — So the micro-kernel reads perfectly contiguous, aligned tiles in the order it needs, maximising vector loads and cache use.
2. *What does linalg.pack express?* — A layout change that tiles dimensions into inner blocks (with padding), so later ops work on blocked data.
3. *Why combine compiler codegen with microkernels?* — The compiler handles fusion and the outer loops while a tuned microkernel gets peak performance on the inner loop for each target.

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
- Q:: Op that relayouts into tiles in MLIR? ;; A:: linalg.pack.
- Q:: What are IREE encodings? ;; A:: Layout hints on tensors that are resolved per target late in compilation.
- Q:: When does packing pay off? ;; A:: When packed data is reused enough to amortise the copy.
- Q:: Can weight packing happen at compile time? ;; A:: Yes, for constant weights.
- Q:: What is a ukernel? ;; A:: A hand-optimised inner routine called from generated code.

## You can now…
- [ ] TODO

## References
TODO
