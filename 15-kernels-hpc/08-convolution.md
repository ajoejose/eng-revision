---
title: "Convolution kernels"
tier: brief
crash: 4w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Convolution kernels

> **Prereqs:** [GEMM: naive to peak](12-gemm-naive-to-peak.md), [CNNs](../10-dl-fundamentals/03-cnns.md) · **Home of:** convolution algorithms · **Used by:** [data tiling and ukernels](../14-mlir-ml-compilers/15-data-tiling-and-ukernels.md)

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
CNNs (vision, audio front ends, many edge models) spend most of their time in convolutions. The best algorithm depends on kernel size, channels and stride, and the layout decides whether vector or matrix units can be used at all.

## Mental model
A convolution is a GEMM in disguise:
```
output[n, p, q, k] = Σ_{c, r, s} input[n, p·stride + r, q·stride + s, c] · weight[k, r, s, c]
GEMM view:  M = N·P·Q (output pixels),  N = K (output channels),  K = C·R·S (patch size)
```
FLOPs = 2 · N·P·Q · K · C·R·S.

## Core concepts
- **Direct**: loop nest over the formula, tiled over output pixels and channels; blocked layouts (e.g. NCHWc with c = vector width) let the inner loop vectorise over channels. Good when im2col's memory is too costly.
- **im2col + GEMM**: copy each R×S×C patch into a row, then call GEMM. Simple, reuses tuned GEMMs; costs ~R·S× the input in extra memory and traffic.
- **Implicit GEMM**: compute the patch addresses on the fly inside a GEMM kernel; no materialised matrix. Standard on GPUs (cuDNN, CUTLASS).
- **Winograd** F(m×m, r×r): transforms tiles so fewer multiplies are needed. F(2×2, 3×3): 16 multiplies instead of 36 per 2×2 output tile (2.25×). Adds transform cost and numerical error, worse at low precision.
- **FFT**: convolution becomes pointwise product; pays off for large kernels.
- **Depthwise** (one filter per channel): no reduction over C, AI is low, memory-bound; needs a different kernel (vectorise across channels or spatial positions). **Pointwise** (1×1) conv is a plain GEMM.
- **Layouts**: NHWC (channels-last) for tensor cores and most NPUs; NCHW historic default in PyTorch; blocked NCHWc on CPUs (oneDNN).
- **Fusion**: bias, BatchNorm (folded into weights at inference), activation and requant go in the epilogue.

## In my work
On AIE, convolutions are typically mapped as implicit-GEMM style: input rows streamed through memory tiles, the DMA's multi-dimensional address generation doing the "im2col" reshaping on the fly, and the core running a matmul-like kernel over channels. Depthwise layers are a common bottleneck because they don't use the MAC array well.

## Across the industry
| Library | Main approach |
|---|---|
| cuDNN / CUTLASS | implicit GEMM, Winograd, FFT variants, heuristics/autotune |
| MIOpen (AMD) | implicit GEMM, Winograd, solver search |
| oneDNN (CPU) | direct with blocked layouts, Winograd |
| XNNPACK (mobile CPU) | indirect GEMM (pointer-array im2col) |

## Gotchas
- Stride and dilation break simple im2col indexing; test them explicitly.
- Padding must be applied consistently (zeros at the border) in every algorithm.
- Winograd at FP16/INT8 can exceed accuracy tolerances.
- Layout conversions around each conv (NCHW ↔ NHWC) can cost more than the conv.

## Recall
- Q:: What does im2col produce? ;; A:: A matrix where each column is a flattened input patch.
- Q:: Memory cost of explicit im2col? ;; A:: Roughly kernel area × input size.
- Q:: Which layout suits tensor-core convs? ;; A:: NHWC (channels-last).
- Q:: Kernel size where FFT conv helps? ;; A:: Large kernels.
- Q:: Multiply saving of Winograd F(2×2, 3×3)? ;; A:: About 2.25×.

## You can now…
- [ ] Write the conv-as-GEMM dimensions and FLOP count
- [ ] Choose between direct, implicit GEMM, Winograd and FFT
- [ ] Explain why depthwise convs are memory-bound

## References
- Chetlur et al., cuDNN: Efficient Primitives for Deep Learning (2014)
- Lavin and Gray, Fast Algorithms for Convolutional Neural Networks (2016)
- Dukhan, The Indirect Convolution Algorithm (2019)
