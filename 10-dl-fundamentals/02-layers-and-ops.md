---
title: "Layers and operators"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Layers and operators

> **Prereqs:** [how networks learn](01-how-networks-learn.md), [performance models](../02-computer-architecture/10-performance-models.md) · **Home of:** op classes and their FLOP/byte profiles · **Used by:** [transformers](04-transformers.md), [elementwise and fusion](../15-kernels-hpc/05-elementwise-and-fusion.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Linear/matmul** layers dominate FLOPs (compute-bound when large); **elementwise** ops (activations, adds) and **normalisations** are memory-bound.
- Convolutions are matmul-like (im2col view); attention combines matmuls with softmax.
- **Reductions** (sum, mean, softmax denominators, norms) need cross-element communication.
- Data-movement ops (reshape, transpose, concat, gather) do no math but can cost real time.
- Fusing memory-bound ops into neighbouring matmuls removes round trips to memory.

**Must-know numbers and formulas**
- Linear layer (batch B, in K, out N): 2·B·K·N FLOPs, reads K·N weights.
- Elementwise op on n FP16 values: n FLOPs vs 4n bytes → AI ≈ 0.25.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Which ops are compute-bound and which memory-bound?* — Large matmuls and convolutions are compute-bound; elementwise ops, normalisations, softmax and data movement are memory-bound.
2. *Why fuse an activation into the preceding matmul?* — The activation is memory-bound; applying it in the matmul's epilogue avoids writing and re-reading the whole output.
3. *Why can transposes and reshapes be expensive?* — They may force a real memory copy with poor access patterns, using bandwidth without doing math.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
A model is a graph of a few op classes. Knowing each class's FLOPs and bytes tells you, before profiling, which ops are compute-bound, which are memory-bound and where fusion pays.

## Mental model
Sort every op by arithmetic intensity (FLOPs per byte):
```
high AI (compute-bound)     matmul, conv, attention QK^T / PV (large shapes)
low AI (memory-bound)       elementwise, norms, softmax, reductions
zero AI (pure movement)     reshape, transpose, concat, gather, KV-cache copy
```
Compute-bound ops want good tiling; memory-bound ops want fusion.

## Core concepts
| Op | FLOPs | Bytes (BF16) | AI |
|---|---|---|---|
| Linear, batch B, K→N | 2·B·K·N | 2(BK + KN + BN) | ≈ B for B ≪ K, N |
| Conv (output H·W·Cout, kernel R·S·Cin) | 2·H·W·Cout·R·S·Cin | inputs + weights + outputs | high |
| Elementwise (n values, 1 in 1 out) | ~n | 4n | ~0.25 |
| LayerNorm / RMSNorm | ~5–8 per element | read + write | ~1 |
| Softmax over row of n | ~5n (max, sub, exp, sum, div) | read + write | ~1 |

- **Linear** = matmul + bias; with batch 1 (decode) AI ≈ 1, so it's bandwidth-bound: the reason LLM decode is memory-bound.
- **Convolution** = matmul in disguise (im2col, or implicit GEMM); depthwise convs have low AI.
- **Normalisation** (BatchNorm, LayerNorm, RMSNorm): reductions for mean/variance, then elementwise scale. BatchNorm folds into the preceding conv at inference.
- **Activations**: ReLU, GELU, SiLU/SwiGLU; transcendental ones need approximations on NPUs (LUTs, polynomials).
- **Attention**: QKᵀ (matmul), softmax (reduction), PV (matmul); FlashAttention fuses all three.
- **Embedding / gather**: lookups, pure memory traffic. **Data movement**: transposes and layout changes can be eliminated by the compiler with layout propagation.
- **Epilogue fusion**: bias + activation + quantise inside the matmul's output loop, saving a full read and write of the output.

## In my work
On an NPU the split is stark: matmuls run on the vector/matrix units at high utilisation, while softmax, norms and GELU often dominate time unless fused, because each one is a full trip through memory tiles and DMA. Op-level FLOP and byte counts are the first thing to compute when a model is slower than expected.

## Across the industry
| Platform | How memory-bound ops are handled |
|---|---|
| NVIDIA | fused kernels (cuDNN, TensorRT, Triton from torch.compile) |
| TPU | XLA fusion into the producing/consuming op |
| AIE/XDNA | fused kernels per tile; vector units for elementwise |

## Gotchas
- FLOP counts use 2 per multiply-accumulate.
- Reshape is free only if no data actually moves; transposes usually move.
- Small-batch linear layers are bandwidth-bound regardless of FLOPs.

## Recall
- Q:: FLOPs of a linear layer for batch B? ;; A:: 2·B·K·N.
- Q:: Arithmetic intensity of elementwise ops? ;; A:: Very low, well under 1 FLOP per byte.
- Q:: What is a reduction op? ;; A:: One that combines many elements into fewer (sum, max, mean).
- Q:: Which op class dominates transformer FLOPs? ;; A:: Matrix multiplies.
- Q:: What is an epilogue? ;; A:: Work fused at the end of a matmul kernel, such as bias, activation or quantisation.

## You can now…
- [ ] Compute FLOPs, bytes and AI for linear, conv, elementwise and softmax
- [ ] Predict which ops in a model are memory-bound
- [ ] Explain epilogue fusion and why it pays

## References
- Williams, Waterman and Patterson, Roofline (CACM 2009)
- Dao et al., FlashAttention (2022)
- NVIDIA Deep Learning Performance Guide
