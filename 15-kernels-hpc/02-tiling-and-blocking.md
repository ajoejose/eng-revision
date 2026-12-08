---
title: "Tiling and blocking for kernels"
tier: core
crash: 1w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tiling and blocking for kernels

> **Prereqs:** [Caches](../02-computer-architecture/05-caches.md), [roofline](../02-computer-architecture/10-performance-models.md), [loop transformations](../13-compilers/09-loop-transformations.md) · **Home of:** choosing tile sizes for kernels · **Used by:** [GEMM capstone](12-gemm-naive-to-peak.md), [FlashAttention](09-attention-and-flashattention.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Tile for **each memory level**: DRAM → L2/shared/memory tile → L1/local memory → registers.
- Choose tile sizes so the working set fits the level (with double buffering, about half of it) and reuse is high.
- Tile shapes also need to match hardware: vector width, matrix-unit shapes (e.g. 16×16×16), cache lines and bank layout.
- Bigger tiles mean more reuse but fewer tiles to parallelise across cores and more register pressure.
- Handle edges: remainder tiles via masking, padding or separate code.

**Must-know numbers and formulas**
- Working set of a (Tm × Tk) A-tile, (Tk × Tn) B-tile, (Tm × Tn) C-tile = (Tm·Tk + Tk·Tn + Tm·Tn) × bytes.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you pick tile sizes?* — Fit the tiles' working set into the target memory level (halved if double-buffered), align to hardware shapes and vector widths, keep enough tiles for parallelism, then autotune nearby options.
2. *Why tile at several levels?* — Each memory level has its own capacity and bandwidth; reuse at each level keeps the next level from becoming the bottleneck.
3. *What's the trade-off of larger tiles?* — More reuse and less traffic, but less parallelism, more register or memory pressure, and larger remainders.

</details>
<!-- p0:end -->

---

## Why it exists

Fast memory is small, and big memory is slow. A kernel that streams its operands from DRAM or HBM for every use runs at memory speed, far below the compute peak. Tiling breaks the problem into blocks small enough to sit in fast memory, so each value fetched from slow memory is reused many times. It's the single most important kernel technique, and the [loop transformation](../13-compilers/09-loop-transformations.md) that ML compilers spend the most effort on.

## Mental model

Cooking for a banquet from a pantry down the hall. Walking to the pantry for every ingredient for every plate is slow. Instead you bring a tray of ingredients to the counter (tile into fast memory), make many plates from it (reuse), and only then fetch the next tray. A bigger counter means bigger trays and fewer trips, but there's a limit to the counter, and you still want several cooks working in parallel.

```
   C (M×N)                   A (M×K)                B (K×N)
   ┌───┬───┬───┐            ┌───┬───┬───┐          ┌───┬───┬───┐
   │   │ ▓ │   │   =  Σ_k   │   │   │   │    ×     │   │ ▓ │   │  ← one column of B tiles
   ├───┼───┼───┤            ├───┼───┼───┤          ├───┼───┼───┤
   │   │   │   │            │ ▓ │ ▓ │ ▓ │ ← one row │   │ ▓ │   │
   └───┴───┴───┘            └───┴───┴───┘  of A    └───┴───┴───┘
   one output tile ▓ = sum over k of (A tile) × (B tile), each tile loaded once per step
```

**Where the analogy breaks:** in hardware there are several "counters" nested inside each other (registers inside L1 inside L2), and you tile for each one at once.

## Core concepts

### 1. Reuse is the point
For GEMM with square T×T tiles, each tile step loads 2·T² elements and performs 2·T³ FLOPs, so arithmetic intensity relative to the slower level is about T FLOP per element loaded, or **T/4 FLOP/B in FP32**. Doubling T doubles reuse. Running example: on the repo's example CPU (ridge 20 FLOP/B), tiles of about 80 or more move GEMM from memory-bound to compute-bound.

### 2. Tile for every level of the hierarchy
| Level | CPU | NVIDIA GPU | AIE-ML |
|---|---|---|---|
| Outer (slow → mid) | DRAM → L2/L3 block | HBM → shared memory (block tile) | DDR → memory tile |
| Middle | L2 → L1 panel | shared memory → registers (warp tile) | memory tile → tile local memory |
| Inner | registers (micro-kernel) | registers (thread tile) + tensor-core fragments | vector registers + accumulators |

Each level gets its own tile sizes; the inner ones are covered in [vectorisation and registers](03-vectorization-and-registers.md).

### 3. Choosing tile sizes
1. **Capacity:** the working set (A tile + B tile + C tile, × bytes) must fit the level, and about half of it if you double-buffer.
2. **Hardware shape:** multiples of the vector width, matrix-unit shape (e.g. 16×16×16), cache line, and shared-memory bank layout.
3. **Parallelism:** enough tiles to keep every core or SM busy (M/Tm × N/Tn ≥ a few per unit). Small problems need smaller tiles or split-K.
4. **Pressure:** larger tiles need more registers or local memory per unit, which can lower occupancy or cause spills.
5. **Tune:** start from a model-based guess, then [autotune](11-autotuning.md) nearby values.

### 4. Loop order inside and between tiles
Order loops so the innermost walks memory contiguously, and so the operand reused most stays resident longest. In GEMM, keeping the C tile in registers while streaming over k is the usual choice (output-stationary).

### 5. Edges
When sizes aren't multiples of the tile: pad to a multiple (simple, wastes work), mask out-of-range lanes (GPU/Triton style), or generate separate remainder code (CPU compilers). Edge handling is the most common source of bugs; test sizes like 197 or 1023.

### 🔬 P2: Beyond square tiles
- **Rectangular tiles** balance A and B reuse when M, N, K differ.
- **Split-K and Stream-K** divide the reduction dimension to create parallelism for skinny problems, at the cost of a final reduction.
- **Cache-oblivious recursion** tiles implicitly at every level by recursive halving.
- **Swizzled tile order** (rasterisation) launches neighbouring tiles together so they share L2 data.

## In my work

On AIE-ML, tiling is explicit and multi-level: shim DMA brings tiles of A and B from DDR into a memory tile, which reshapes and broadcasts sub-tiles into compute tiles' local memory (64 KB on AIE-ML, double-buffered, so roughly half is usable per operand set), where the core runs a matrix micro-kernel. Prompts:
- How many bytes of local memory does a double-buffered (m×k, k×n, m×n) int8/int32 tile set need, and what's the largest square tile that fits?
- Why does broadcasting from a memory tile change the best tile shape compared with a GPU?

## Across the industry

| | CPU BLAS (GotoBLAS/BLIS) | CUTLASS / Triton (GPU) | XLA (TPU) | MLIR-AIE / IREE |
|---|---|---|---|---|
| Who chooses tiles | library designers, per CPU | templates/configs + autotuning | the compiler | compiler or programmer |
| Levels | L3/L2/L1/registers | block/warp/thread (+ cluster) | VMEM / registers | DDR/mem tile/local/registers |
| Edge handling | packing with padding | predication / masks | padding | padding or remainder kernels |

## Gotchas

- **Forgetting double buffering in the capacity budget**: tiles that fit once don't fit twice.
- **Tiles too big for the problem**: fewer tiles than cores leaves hardware idle.
- **Ignoring cache associativity**: power-of-two leading dimensions make tiles conflict in the same sets; pad.
- **Untested edges**: correct at 1024, wrong at 1000.

## Recall
- Q:: Memory levels to tile for on a GPU? ;; A:: Global → shared memory → registers.
- Q:: Memory levels on AIE-ML? ;; A:: DDR → memory tile → tile local memory → registers.
- Q:: Why halve capacity with double buffering? ;; A:: Two copies of each buffer must fit.
- Q:: How are edge tiles handled? ;; A:: Masking, padding or remainder code.
- Q:: Reuse of a square tile T in GEMM? ;; A:: Each element is used T times.

## You can now…
- [ ] Explain why tiling raises arithmetic intensity, with the T/4 rule for FP32 GEMM.
- [ ] List the tiling levels on a CPU, a GPU and AIE-ML.
- [ ] Choose tile sizes from capacity, hardware shape, parallelism and register pressure.
- [ ] Handle edge tiles by padding, masking or remainder code.

## References
- K. Goto, R. van de Geijn, *Anatomy of High-Performance Matrix Multiplication*, ACM TOMS 2008.
- NVIDIA CUTLASS documentation: efficient GEMM and the hierarchical tiling model.
- AMD AM020, *AI Engine-ML Architecture Manual* (memory tiles and DMA).
