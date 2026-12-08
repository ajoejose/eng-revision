---
title: "LayerNorm and RMSNorm"
tier: brief
crash: 4w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LayerNorm and RMSNorm

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Welford, fused norms

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **LayerNorm**: normalise each row by its mean and variance, then scale and shift; **RMSNorm** skips the mean (cheaper, common in LLMs).
- Both are row reductions followed by elementwise ops: memory-bound, so do one read and one write.
- Use **Welford's algorithm** (or two-pass with care) for numerically stable variance.
- Fuse with the preceding residual add and following quantisation or matmul prologue.
- One warp or block per row; vectorised loads; accumulate in FP32.

**Must-know numbers and formulas**
- LayerNorm: y = (x − μ) / √(σ² + ε) · γ + β. RMSNorm: y = x / √(mean(x²) + ε) · γ.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *LayerNorm vs RMSNorm?* — LayerNorm subtracts the mean and divides by the standard deviation; RMSNorm only divides by the root mean square, saving a reduction and usually working as well in LLMs.
2. *Why use Welford's algorithm?* — Computing variance as E[x²] − E[x]² cancels catastrophically for large means; Welford updates mean and variance incrementally and stably.
3. *What should a fused LayerNorm kernel fuse?* — The residual add before it, and scaling/shift and any quantisation after it, so the row is read and written once.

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
- Q:: RMSNorm formula? ;; A:: x / √(mean(x²) + ε) · γ.
- Q:: Accumulate norms in which precision? ;; A:: FP32.
- Q:: Is LayerNorm compute- or memory-bound? ;; A:: Memory-bound.
- Q:: What does ε do? ;; A:: Avoids division by zero.
- Q:: Parallel mapping for a LayerNorm kernel? ;; A:: One warp or block per row.

## You can now…
- [ ] TODO

## References
TODO
