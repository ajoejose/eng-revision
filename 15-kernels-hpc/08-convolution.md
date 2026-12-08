---
title: "Convolution kernels"
tier: brief
crash: 4w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Convolution kernels

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** direct, im2col, Winograd, depthwise

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Direct** convolution loops over output pixels, channels and the kernel window; efficient with careful tiling and layouts.
- **im2col** unrolls patches into a matrix so convolution becomes GEMM: simple and fast with good GEMMs, at the cost of extra memory (implicit GEMM avoids materialising it).
- **Winograd** reduces multiplies for small kernels (3×3) at the cost of numerical error and transforms; **FFT** helps for large kernels.
- **Depthwise** convs are memory-bound and need different kernels from dense convs.
- Layout choice (NHWC, blocked channels) is crucial for vectorisation and tensor cores.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is implicit GEMM?* — Computing convolution as a GEMM by generating im2col indices on the fly inside the kernel instead of materialising the big matrix.
2. *When does Winograd help and what's the catch?* — For small kernels like 3×3 with enough channels it cuts multiplies (about 2.25× for F(2×2, 3×3)), but adds transforms and numerical error, which is worse at low precision.
3. *Why are depthwise convs handled separately?* — Each channel has its own small filter, so there's little reuse; they're memory-bound and need different tiling than dense convs.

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
- Q:: What does im2col produce? ;; A:: A matrix where each column is a flattened input patch.
- Q:: Memory cost of explicit im2col? ;; A:: Roughly kernel area × input size.
- Q:: Which layout suits tensor-core convs? ;; A:: NHWC (channels-last).
- Q:: Kernel size where FFT conv helps? ;; A:: Large kernels.
- Q:: Multiply saving of Winograd F(2×2, 3×3)? ;; A:: About 2.25×.

## You can now…
- [ ] TODO

## References
TODO
