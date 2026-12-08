---
title: "Lowering quantised models"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Lowering quantised models

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** QDQ patterns, requantisation folding (links 10/07)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Quantised models arrive as **QDQ** patterns: quantize/dequantize ops around float ops ([10/07](../10-dl-fundamentals/07-quantization.md) has the math).
- The compiler **folds** QDQ into integer ops: int8 matmul/conv with int32 accumulation, then **requantisation** (scale, round, add zero point, clamp).
- Scales fold into fixed-point multipliers and shifts on integer hardware.
- Fusing activations (ReLU becomes a clamp) and bias into the requantisation epilogue avoids extra passes.
- Per-channel scales become vectors applied in the epilogue.

**Must-know numbers and formulas**
- Requantise: q_out = clamp(round(acc × M) + z_out), with M = s_in·s_w / s_out as fixed-point multiplier and shift.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a compiler turn QDQ patterns into integer kernels?* — It matches dequantize → float op → quantize, replaces it with an integer op on the quantised inputs, accumulates in int32, and adds a requantisation epilogue with the combined scale.
2. *Why convert scales to fixed-point multipliers?* — Integer-only hardware can't multiply by floats; a 32-bit multiplier plus shift gives the same rescaling.
3. *How is ReLU fused into requantisation?* — As a clamp of the output to the zero point's lower bound.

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
- Q:: What does QDQ stand for? ;; A:: Quantize–dequantize.
- Q:: Accumulator type for int8 GEMM? ;; A:: int32.
- Q:: Where are bias and activation applied? ;; A:: In the requantisation epilogue.
- Q:: How are per-channel scales handled? ;; A:: As a vector of multipliers in the epilogue.
- Q:: Why fold quantisation in the compiler? ;; A:: To avoid float work and extra memory passes.

## You can now…
- [ ] TODO

## References
TODO
