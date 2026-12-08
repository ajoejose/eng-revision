---
title: "Convolutional networks"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Convolutional networks

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** convolution, pooling, depthwise and pointwise, receptive field

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **convolution** slides small filters over the input, sharing weights across positions; output channels = number of filters.
- Cost: 2 × N × H_out × W_out × C_out × C_in × K_h × K_w FLOPs.
- **Pooling** downsamples; **stride** and **padding** control output size.
- **Depthwise** (one filter per channel) + **pointwise** (1×1) convolutions cut FLOPs heavily (MobileNet) but are more memory-bound.
- The **receptive field** grows with depth; CNNs remain common in vision and on edge NPUs.

**Must-know numbers and formulas**
- Output size = (in + 2·pad − kernel) / stride + 1.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why are depthwise-separable convolutions efficient?* — They split spatial filtering (per channel) from channel mixing (1×1), cutting FLOPs and parameters by roughly the kernel area.
2. *How is a convolution turned into a GEMM?* — im2col unrolls each receptive-field patch into a column so the convolution becomes a matrix multiply with the filters.
3. *Why are depthwise convs hard on accelerators?* — Low arithmetic intensity and little reuse across channels, so they're memory-bound and underuse matrix units.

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
- Q:: Output size formula? ;; A:: (in + 2·pad − kernel) / stride + 1.
- Q:: What is a 1×1 convolution? ;; A:: A per-pixel linear layer across channels.
- Q:: What does pooling do? ;; A:: Downsamples by taking max or average over windows.
- Q:: What is weight sharing in CNNs? ;; A:: The same filter is applied at every position.
- Q:: What is the receptive field? ;; A:: The input region that influences one output value.

## You can now…
- [ ] TODO

## References
TODO
