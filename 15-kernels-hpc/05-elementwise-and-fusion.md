---
title: "Elementwise ops and fusion"
tier: brief
crash: 4w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Elementwise ops and fusion

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** memory-bound kernels, fusion, epilogues

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Elementwise ops do a few FLOPs per element, so they're **memory-bound**: runtime ≈ bytes ÷ bandwidth.
- Fuse chains of elementwise ops (and into the epilogue of matmuls or convs) so data is read and written once.
- Vectorise loads and stores (128-bit per thread on GPUs), use grid-stride loops, and avoid unnecessary type conversions.
- Broadcasting and strided inputs can break coalescing; handle the common contiguous case fast.
- Compilers (Inductor, XLA, MLIR) do most of this fusion automatically.

**Must-know numbers and formulas**
- Time ≈ (bytes read + bytes written) ÷ bandwidth.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How fast can a fused add + ReLU on 100M FP16 values run on a 3 TB/s GPU?* — Read 2 inputs (400 MB) + write 200 MB = 600 MB ÷ 3 TB/s ≈ 0.2 ms; that's the target to compare against.
2. *Why fuse elementwise ops into a matmul epilogue?* — The matmul output is already in registers; applying bias and activation there avoids writing and re-reading the whole tensor.
3. *How do you speed up a memory-bound kernel?* — Fewer bytes: fuse, use lower precision, avoid redundant reads; better bandwidth use: vectorised, coalesced accesses.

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
- Q:: Are elementwise kernels compute- or memory-bound? ;; A:: Memory-bound.
- Q:: What's an epilogue fusion? ;; A:: Applying elementwise work at the end of a matmul kernel.
- Q:: Speed-of-light time for a memory-bound kernel? ;; A:: Bytes moved ÷ peak bandwidth.
- Q:: Why vectorised loads? ;; A:: Fewer instructions and full-width memory transactions.
- Q:: Who usually fuses these in PyTorch 2? ;; A:: Inductor.

## You can now…
- [ ] TODO

## References
TODO
