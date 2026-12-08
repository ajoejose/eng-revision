---
title: "CUDA patterns"
tier: core
crash: 1w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# CUDA patterns

> **Prereqs:** [CUDA basics](03-cuda-basics.md), [reductions and softmax](../15-kernels-hpc/06-reductions-and-softmax.md), [tiling](../15-kernels-hpc/02-tiling-and-blocking.md) · **Home of:** standard CUDA kernel patterns · **Used by:** interview drills, [GEMM capstone](../15-kernels-hpc/12-gemm-naive-to-peak.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Reduction**: each thread sums several elements, then warp shuffles, then shared memory across warps, then one atomic or a second pass.
- **Scan** (prefix sum): work-efficient Blelloch or warp-level scans, used in compaction and sorting.
- **Transpose**: load a tile into shared memory coalesced, write it out coalesced, pad the tile (`[32][33]`) to avoid bank conflicts.
- **Tiled GEMM**: each block loads A and B tiles into shared memory, each thread computes a small register tile, loop over K (then tensor cores, double buffering).
- **Softmax per row**: one warp or block per row, online max/sum in registers, one read and one write.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Write the structure of a fast CUDA reduction.* — Grid-stride loop for per-thread partial sums → __shfl_down_sync within each warp → lane 0 writes to shared memory → first warp reduces those → atomicAdd (or a second kernel) for the global result.
2. *Why does a naive transpose run slowly?* — Either reads or writes are strided across threads (uncoalesced); staging through a padded shared-memory tile makes both coalesced.
3. *How does each thread in a tiled GEMM increase reuse?* — It computes a small block of outputs (e.g. 8×8) in registers, so each value loaded from shared memory feeds several FMAs.

</details>
<!-- p0:end -->

---

## Why it exists

Most GPU kernels are built from a handful of patterns: reduction, scan, transpose, tiled matrix multiply, and row-wise operations like softmax. Interviews ask you to write these in 30–45 minutes and then optimise them. Knowing each pattern's structure and its standard optimisations lets you write them quickly and explain every choice.

## Mental model

Patterns are like standard plays in a sport: you don't invent the play during the game, you recognise the situation and run the play you've practised, adjusting the details.

```
 Reduction:  thread partials → warp shuffle → shared mem → block result → atomic / 2nd pass
 Transpose:  coalesced read → shared tile [32][33] → __syncthreads → coalesced write
 Tiled GEMM: load A,B tiles → shared → each thread: register tile of C → loop over K tiles
 Softmax:    one warp per row → max (shuffle) → sum of exp (shuffle) → normalise → write
```

**Where the analogy breaks:** the best version of each play depends on the shape and the GPU generation, so you still profile.

## Core concepts

### 1. Reduction
Grid-stride accumulate per thread → `__shfl_down_sync` loop (offsets 16, 8, 4, 2, 1) → lane 0 of each warp writes to shared memory → first warp reduces those → one `atomicAdd` per block (or a second kernel for determinism). Memory-bound: target is input bytes ÷ bandwidth.

### 2. Scan (prefix sum)
Warp-level inclusive scan with shuffles (`__shfl_up_sync`), then scan the warp totals in shared memory, then add offsets. Large arrays use a block-level scan plus a scan of block sums (or decoupled look-back in a single pass). Used in stream compaction, radix sort and histogram-based algorithms.

### 3. Transpose
Naive transpose has either reads or writes strided. Read a 32×32 tile coalesced into shared memory, synchronise, and write it transposed coalesced. Pad the tile to 33 columns so column reads hit different banks. Target: close to copy bandwidth.

### 4. Tiled GEMM
Each block computes a BM×BN tile of C. Loop over K in steps of BK: cooperatively load A (BM×BK) and B (BK×BN) tiles into shared memory, synchronise, each thread multiplies its sub-tile into a register tile (e.g. 8×8), synchronise, repeat. Then improve with: vectorised loads (float4), double-buffered shared memory, tensor cores (WMMA/MMA), and async copies.

### 5. Row-wise softmax / layernorm
One warp per row for rows up to a few thousand elements: each lane loads a strided slice, computes a local max, warp-reduces it, computes exp and sum, warp-reduces the sum, normalises and writes. One read and one write per element.

### Running example: interview progression for tiled GEMM
1. Naive one-thread-per-output kernel (correct, slow).
2. Shared-memory tiles (BM = BN = 32): global traffic drops by about the tile width.
3. Register tiling per thread (each computes 4×4 or 8×8): more FMAs per shared-memory load.
4. Vectorised and double-buffered loads, then tensor cores.
State expected gains at each step and how you'd measure them.

### 🔬 P2: Advanced patterns
Split-K GEMM, persistent kernels (a fixed grid that loops over tiles), decoupled look-back scan, warp-specialised pipelines with TMA, and histogramming with shared-memory privatisation.

## In my work

Prompts:
- Which of these patterns map directly to AIE (tiled GEMM, row-wise ops) and which need a different structure (scan, transpose)?
- How does a transpose work on AIE, where memory-tile DMAs can reshape data?

## Across the industry

| Pattern | CUDA hand-written | Triton | CUB / Thrust | CUTLASS |
|---|---|---|---|---|
| Reduction / scan | warp shuffles + shared | `tl.sum`, `tl.cumsum` | `DeviceReduce`, `DeviceScan` | — |
| Transpose | shared tile + padding | block load/store with layouts | — | — |
| GEMM | shared + register tiles + MMA | `tl.dot` with autotune | — | templates with full pipelines |

## Gotchas

- **Missing `__syncthreads()`** between loading a shared tile and using it (or before overwriting it).
- **Bank conflicts** from unpadded 32-wide shared arrays.
- **Wrong reduction results** from assuming a block size that's a power of two.
- **Writing the optimised version first** in an interview; start correct, then improve.

## Recall
- Q:: Why grid-stride loops? ;; A:: One kernel handles any size and each thread does enough work to amortise overhead.
- Q:: Padding trick for transpose? ;; A:: Declare tile[32][33].
- Q:: What does a scan compute? ;; A:: Prefix sums.
- Q:: When use atomics in reductions? ;; A:: To combine per-block results, sparingly.
- Q:: Two levels of tiling in GEMM? ;; A:: Shared-memory tiles per block and register tiles per thread.

## You can now…
- [ ] Write a warp-shuffle reduction, a padded transpose and a shared-memory tiled GEMM.
- [ ] Explain how scan works at warp and block level.
- [ ] Write a one-warp-per-row softmax.
- [ ] Explain the optimisation progression for each pattern in an interview.

## References
- M. Harris, *Optimizing Parallel Reduction in CUDA*; *An Efficient Matrix Transpose in CUDA C/C++* (NVIDIA blogs).
- D. Merrill, M. Garland, *Single-pass Parallel Prefix Scan with Decoupled Look-back*, 2016.
- S. Boehm, *How to Optimize a CUDA Matmul Kernel for cuBLAS-like Performance*.
