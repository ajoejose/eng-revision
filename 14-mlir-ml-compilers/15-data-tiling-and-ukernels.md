---
title: "Data tiling and microkernels"
tier: brief
crash: none
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Data tiling and microkernels

> **Prereqs:** [tiling and fusion in MLIR](07-tiling-and-fusion-in-mlir.md), [GEMM: naive to peak](../15-kernels-hpc/12-gemm-naive-to-peak.md) · **Home of:** data tiling and microkernels · **Used by:** [IREE, XLA and TVM](12-iree-xla-tvm.md), [convolution](../15-kernels-hpc/08-convolution.md)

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
Loop tiling changes the iteration order; **data tiling** changes the memory layout so each tile is contiguous and matches the hardware's matrix/vector shape. High-performance BLAS libraries have always packed operands this way; ML compilers now do it explicitly in IR, and call hand-written microkernels for the innermost tile.

## Mental model
```
A (M×K, row-major) ─pack─▶ A' (M/16 × K/2 × 16 × 2)   each 16×2 inner tile contiguous, matching a 16×2 MAC shape
                     inner loop: ukernel(A'tile, B'tile, C'tile) — one vectorised, hand-tuned routine
C' ─unpack─▶ C (M×N row-major)
```

## Core concepts
- **pack / unpack** (`linalg.pack`, `linalg.unpack`; formerly `tensor.pack/unpack`): `inner_dims_pos`, `inner_tiles` and `outer_dims_perm` describe the blocked layout; padding handles sizes not divisible by tiles.
- **Why it helps**: unit-stride loads of whole tiles, no TLB/cache conflicts from large strides, layout matched to vector/matrix instruction operands, simpler inner loops.
- **When it pays**: packing costs a read and write of the tensor; it pays when the packed tensor is reused (weights across batches, large GEMMs where each tile is read many times) or when packing fuses with the producer. **Constant weights are packed at compile time** (zero run-time cost).
- **Encodings (IREE)**: tensors carry an encoding attribute ("this is a matmul LHS"); late in compilation, per target, the encoding resolves to concrete pack tile sizes (e.g. 16×1 for AVX-512, different for Arm SVE, AMDGPU or AIE). Lets front-end passes stay target-agnostic.
- **Propagation**: move pack/unpack ops through elementwise ops and cancel adjacent unpack→pack pairs, so tensors stay packed across a chain of ops.
- **Microkernels (ukernels)**: hand-optimised inner routines (mmt4d in IREE, BLIS micro-kernels, AIE matmul kernels) called from generated code for the hot tile; the compiler handles outer loops, distribution and data movement. Trade-off: peak performance vs generality and maintenance.

## In my work
AIE matmul kernels expect operands in a specific blocked layout matching the `aie::mmul` shape (e.g. r×s × s×t tiles for int8/bf16). Data tiling is done partly by the DMAs (multi-dimensional address patterns can transpose and block data on the fly between memory tile and core), partly by offline weight packing; the inner kernel is effectively a ukernel. Choosing where packing happens (host, DMA, compile time) is a key mapping decision.

## Across the industry
| System | Approach |
|---|---|
| BLIS / OpenBLAS / oneDNN | pack A and B panels, micro-kernel per ISA |
| IREE | encodings + linalg.pack + mmt4d ukernels |
| XNNPACK | packed weights at init, micro-kernels per ISA |
| CUTLASS | layouts via CuTe, swizzled shared-memory tiles |
| AIE (mlir-aie) | DMA-based relayout + AIE API matmul kernels |

## Gotchas
- Packing an activation used once can cost more than it saves.
- Padding to tile multiples changes results unless padded values are neutral and masked.
- Layout bugs (wrong inner tile order) give plausible-looking wrong outputs; test odd shapes.

## Recall
- Q:: Op that relayouts into tiles in MLIR? ;; A:: linalg.pack.
- Q:: What are IREE encodings? ;; A:: Layout hints on tensors that are resolved per target late in compilation.
- Q:: When does packing pay off? ;; A:: When packed data is reused enough to amortise the copy.
- Q:: Can weight packing happen at compile time? ;; A:: Yes, for constant weights.
- Q:: What is a ukernel? ;; A:: A hand-optimised inner routine called from generated code.

## You can now…
- [ ] Write a pack/unpack for a blocked matmul layout
- [ ] Decide when data tiling pays off and when to pack at compile time
- [ ] Explain IREE encodings and the role of microkernels

## References
- MLIR documentation: linalg.pack and linalg.unpack
- IREE documentation and design notes: data tiling and ukernels
- Van Zee and van de Geijn, BLIS: A Framework for Rapidly Instantiating BLAS Functionality (2015)
- Goto and van de Geijn, Anatomy of High-Performance Matrix Multiplication (2008)
