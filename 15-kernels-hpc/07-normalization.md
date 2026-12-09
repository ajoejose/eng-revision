---
title: "LayerNorm and RMSNorm"
tier: brief
crash: 4w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LayerNorm and RMSNorm

> **Prereqs:** [reductions and softmax](06-reductions-and-softmax.md), [numerics](../01-foundations/08-numerics.md) · **Home of:** normalisation kernels · **Used by:** [transformers](../10-dl-fundamentals/04-transformers.md), [elementwise and fusion](05-elementwise-and-fusion.md)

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
Every transformer layer has two norms (LayerNorm or RMSNorm). They do little math but touch every activation, so a slow norm kernel costs as much as a much bigger matmul. Getting them right is about bandwidth, numerics and fusion.

## Mental model
Per row: **reduce** (statistics) → **broadcast** (scale every element). Memory-bound: aim for exactly one read and one write of the row.
```
row x (hidden = 4096) → [sum, sum of squares in FP32] → μ, σ² → y = (x − μ)·rstd·γ + β
```

## Core concepts
- **LayerNorm**: y = (x − μ)/√(σ² + ε)·γ + β. **RMSNorm**: y = x/√(mean(x²) + ε)·γ (no mean, no β; used in Llama-family models).
- **Variance stability**: one-pass E[x²] − E[x]² cancels catastrophically when mean ≫ std. **Welford's online algorithm**:
```python
n += 1; d = x - mean; mean += d / n; M2 += d * (x - mean)      # var = M2 / n
```
  Partial results merge in parallel (Chan et al.): with δ = mean_b − mean_a, n = n_a + n_b: mean = mean_a + δ·n_b/n, M2 = M2_a + M2_b + δ²·n_a·n_b/n. Two-pass (mean first, then Σ(x − μ)²) is also stable and fine when the row fits on-chip.
- **Mapping**: one warp per row for hidden ≤ ~4K, one block per row for larger; vectorised 128-bit loads; warp shuffles for the reduction; keep the row in registers or shared memory between the two phases.
- **Precision**: inputs BF16/FP16, statistics and math in FP32, output cast back.
- **Fusion**: residual add + norm (`x = x + attn_out; y = norm(x)` in one kernel, writing both), norm + quantisation (emit FP8/INT8 with scale), norm folded into the next matmul's prologue.
- **Backward** needs saved μ and rstd (training only).

## In my work
On AIE, a norm over a 4096-wide row fits in a tile's local memory, so two-pass is cheap; the reduction uses vector adds then a short scalar/shuffle tail, and rsqrt uses an approximation or LUT plus Newton step. The real cost is the DMA round trip, which is why fusing the norm with the residual add or the following quantisation matters.

## Across the industry
| Implementation | Notes |
|---|---|
| Apex / PyTorch fused LayerNorm | warp-per-row CUDA kernels |
| Triton tutorials (layer norm) | block per row, FP32 stats |
| FlashAttention / TensorRT-LLM | fused residual + RMSNorm (+ quant) kernels |

## Gotchas
- Forgetting FP32 accumulation gives visibly wrong outputs for large hidden sizes.
- ε placement differs between frameworks (inside vs outside the sqrt); match the reference.
- RMSNorm "γ + 1" variants (some models store γ − 1) cause silent mismatch.

## Recall
- Q:: RMSNorm formula? ;; A:: x / √(mean(x²) + ε) · γ.
- Q:: Accumulate norms in which precision? ;; A:: FP32.
- Q:: Is LayerNorm compute- or memory-bound? ;; A:: Memory-bound.
- Q:: What does ε do? ;; A:: Avoids division by zero.
- Q:: Parallel mapping for a LayerNorm kernel? ;; A:: One warp or block per row.

## You can now…
- [ ] Write LayerNorm and RMSNorm formulas and a one-read, one-write kernel plan
- [ ] Implement Welford and merge partial statistics
- [ ] Name three useful norm fusions

## References
- Ba et al., Layer Normalization (2016); Zhang and Sennrich, RMSNorm (2019)
- Welford (1962); Chan, Golub and LeVeque, Algorithms for computing the sample variance (1983)
- Triton tutorial: Layer Normalization
