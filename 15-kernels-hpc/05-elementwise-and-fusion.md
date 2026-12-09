---
title: "Elementwise ops and fusion"
tier: brief
crash: 4w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Elementwise ops and fusion

> **Prereqs:** [layers and ops](../10-dl-fundamentals/02-layers-and-ops.md), [performance models](../02-computer-architecture/10-performance-models.md) · **Home of:** elementwise kernels and fusion · **Used by:** [normalisation](07-normalization.md), [graph-level optimisations](../14-mlir-ml-compilers/08-graph-level-optimizations.md)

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
Elementwise ops (activations, adds, casts, scaling) are a large share of op count and, unfused, a large share of runtime. Each one reads and writes the whole tensor; fusing a chain of k ops turns k round trips to memory into one.

## Mental model
Speed of light for a memory-bound kernel = bytes ÷ bandwidth. Example: GELU on 64M BF16 values: read 128 MB + write 128 MB = 256 MB; at 3.35 TB/s (H100) ≈ 76 µs. Three unfused ops ≈ 230 µs; fused ≈ 76 µs.
```
unfused:  HBM → add → HBM → gelu → HBM → cast → HBM     (3 reads, 3 writes)
fused:    HBM → add, gelu, cast in registers → HBM      (1 read, 1 write)
```

## Core concepts
- **Vectorised access**: 128-bit loads/stores per thread (8 BF16 values) on GPUs; wide vector loads on CPUs/AIE. Requires alignment and contiguity.
- **Grid-stride loops**: a fixed number of blocks loop over the tensor, good for any size.
- **Fast paths**: contiguous, same-shape inputs; broadcasting and arbitrary strides go to a slower general path (index math per element).
- **Fusion kinds**:
  - vertical (producer → consumer chains),
  - horizontal (independent ops over the same input),
  - **epilogue** (into matmul/conv output: bias, activation, residual, quantise),
  - **prologue** (into matmul input: dequantise, norm, scale).
- **What blocks fusion**: reductions with a different iteration space, ops needing global data (e.g. full softmax across devices), layout changes, intermediate results needed elsewhere (must still be written).
- **Transcendentals**: exp, tanh, erf are compute-heavier; on NPUs they use LUTs or polynomial approximations, and can make an "elementwise" op compute-bound on weak scalar/vector units.

## In my work
The NPU version of fusion is "keep the tile in local memory": once a matmul tile is in a core's accumulator, applying bias, GELU and requantisation there is nearly free, while a separate elementwise kernel would cost a full DMA round trip through memory tiles and DDR. Graph-level fusion decisions in the compiler drive this.

## Across the industry
| Stack | Who fuses |
|---|---|
| PyTorch 2 | Inductor generates fused Triton (GPU) / C++ (CPU) |
| XLA | loop and input fusion on HLO |
| TensorRT | pattern fusions + Myelin |
| MLIR (IREE) | dispatch region formation, linalg elementwise fusion |

## Gotchas
- Fusing too much can raise register pressure and lower occupancy.
- A fused kernel that recomputes an expensive producer for every consumer can be slower.
- Type conversions in the middle of a chain (BF16 → FP32 → BF16) can change results vs the unfused graph.

## Recall
- Q:: Are elementwise kernels compute- or memory-bound? ;; A:: Memory-bound.
- Q:: What's an epilogue fusion? ;; A:: Applying elementwise work at the end of a matmul kernel.
- Q:: Speed-of-light time for a memory-bound kernel? ;; A:: Bytes moved ÷ peak bandwidth.
- Q:: Why vectorised loads? ;; A:: Fewer instructions and full-width memory transactions.
- Q:: Who usually fuses these in PyTorch 2? ;; A:: Inductor.

## You can now…
- [ ] Compute the speed-of-light time of an elementwise kernel
- [ ] Explain vertical, horizontal, epilogue and prologue fusion
- [ ] Name what prevents fusion

## References
- NVIDIA CUDA Best Practices Guide: memory optimisations
- PyTorch documentation: TorchInductor
- XLA documentation: operation fusion
