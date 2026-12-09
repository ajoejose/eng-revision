---
title: "Triton"
tier: core
crash: 72h
roles: [kernel, compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Triton

> **Prereqs:** [CUDA basics](03-cuda-basics.md), [Python for engineers](../08-build-and-codebases/07-python-for-engineers.md), [tiling](../15-kernels-hpc/02-tiling-and-blocking.md) · **Home of:** the Triton programming model · **Used by:** [Triton compiler](../14-mlir-ml-compilers/11-triton-compiler.md), [PyTorch 2](../14-mlir-ml-compilers/10-pytorch2-compile.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Triton is a Python DSL where each **program instance** works on a **block** (tile) of data, not one thread. You write tile math; the compiler maps it to warps and threads.
- Core API: `tl.program_id` to find your tile, `tl.arange` for offsets, `tl.load` / `tl.store` with **masks** for out-of-range elements, `tl.dot` for tensor-core matmul.
- The compiler handles coalescing, shared-memory staging, software pipelining (`num_stages`) and warp count (`num_warps`).
- `@triton.autotune` tries several block sizes and settings and caches the fastest per input shape.
- Pipeline: Python → Triton IR → TritonGPU IR (with layouts) → LLVM IR → PTX (NVIDIA) or AMDGCN (AMD); it's built on MLIR.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Triton vs CUDA: what's the main difference?* — CUDA programs individual threads and you manage shared memory and synchronisation. Triton programs whole tiles; the compiler handles thread mapping, shared memory and pipelining, so a kernel is shorter at a small performance cost.
2. *Why do Triton loads need masks?* — Tiles have fixed power-of-two sizes; masks stop out-of-bounds lanes from reading or writing when the tensor size isn't a multiple of the block.
3. *What do num_warps and num_stages control?* — num_warps: how many warps run one program instance. num_stages: how many loop iterations the compiler pipelines ahead (multi-buffered loads).

</details>
<!-- p0:end -->

---

## Why it exists

Writing fast CUDA takes a lot of code: shared-memory staging, synchronisation, bank-conflict avoidance, tensor-core fragment handling, pipelining. Triton lets you write kernels in Python at the level of tiles and leaves those details to its compiler, usually reaching most of hand-written performance for GEMMs, attention and fused elementwise or reduction kernels. PyTorch's Inductor generates Triton, and many teams write custom kernels in it, so it's increasingly expected in interviews.

## Mental model

Directing a film rather than instructing every extra. In CUDA you tell each of thousands of extras where to stand. In Triton you say "this group films this scene" (a program instance works on a block), and the assistant directors (the compiler) place the extras, schedule the shots and make sure nobody walks into each other.

```
 @triton.jit
 def kernel(X, Y, N, BLOCK: tl.constexpr):
     pid  = tl.program_id(0)                 # which block am I?
     offs = pid * BLOCK + tl.arange(0, BLOCK) # vector of indices
     mask = offs < N                          # guard the edge
     x = tl.load(X + offs, mask=mask)         # block load (compiler coalesces)
     tl.store(Y + offs, x * 2, mask=mask)
 grid = (triton.cdiv(N, BLOCK),)
 kernel[grid](x, y, N, BLOCK=1024)
```

**Where the analogy breaks:** sometimes the assistant directors make poor choices (layouts, pipelining), and you need to tune hints (`num_warps`, `num_stages`, block sizes) or drop to CUDA for the last few percent.

## Core concepts

### 1. Programs and blocks
A launch creates a grid of **program instances**; each handles a block of data using vector operations on `tl.tensor` values. There are no explicit threads, shared memory or `__syncthreads`.

### 2. Pointers, masks and loads
Build offset tensors with `tl.arange`, add them to base pointers (with strides for 2D), and `tl.load`/`tl.store` with a mask for out-of-range elements (and `other=` for the masked value). Block sizes are `tl.constexpr` powers of two.

### 3. Matmul with `tl.dot`
Load a BLOCK_M × BLOCK_K tile of A and BLOCK_K × BLOCK_N of B, call `tl.dot` (lowered to tensor-core MMA), accumulate in FP32, loop over K, then write the C tile. Program-ID swizzling (grouping blocks) improves L2 reuse.

### 4. Tuning knobs
`num_warps` (warps per program), `num_stages` (software-pipelining depth for loads in loops), block sizes; `@triton.autotune` benchmarks a list of configs keyed by problem size and caches the best.

### 5. Fused kernels
Triton shines at fusing: e.g. a softmax that loads a row once, computes max, exp, sum and normalisation in registers, and stores once; or a matmul with bias and activation in the epilogue.

### Running example: fused softmax and the GEMM thread
Softmax: one program per row, `BLOCK = next_power_of_2(n_cols)`, masked load with `other=-inf`, `tl.max`, `tl.exp`, `tl.sum`, store. GEMM (4096³ BF16): the Triton tutorial matmul with autotuned 128×128×64-style blocks reaches a large fraction of cuBLAS on recent GPUs (measure on yours).

### 🔬 P2: Going further
FlashAttention in Triton (online softmax inside the K loop), persistent kernels, TMA descriptors on Hopper (`tl.make_tensor_descriptor`, 2–5-D, last dimension contiguous; it needs `triton.set_allocator`), and Gluon for explicit layout control.

## In my work

Prompts:
- Triton and IRON both raise the abstraction above threads or tiles. What does each hide, and what must the programmer still decide?
- Could a Triton-like block model target an AIE array, and what would the compiler need to add?

## Across the industry

| | Triton | CUDA | Pallas (JAX) | TileLang / CuTe DSL |
|---|---|---|---|---|
| Unit you program | block | thread | block (refs into VMEM/SRAM) | tile, with explicit layouts |
| Shared memory | implicit | explicit | explicit refs | explicit |
| Targets | NVIDIA, AMD, others in progress | NVIDIA | TPU, GPU | mainly NVIDIA |
| Typical use | custom fused kernels, Inductor | everything, peak tuning | JAX custom kernels | high-performance kernels with control |

## Gotchas

- **Non-power-of-two block sizes:** `tl.arange` needs powers of two; use masks for the remainder.
- **Forgetting masks** reads out of bounds without an error.
- **Accumulating in FP16** instead of FP32 in `tl.dot` loops.
- **Autotuning on one shape** and using the result for very different shapes.

## Recall
- Q:: What does tl.program_id(axis) return? ;; A:: The index of the current program instance along that grid axis, used to pick which tile to process.
- Q:: What does tl.dot lower to? ;; A:: Tensor-core MMA instructions on supported GPUs (e.g. mma/wgmma on NVIDIA, MFMA on AMD).
- Q:: How does a Triton softmax handle a row? ;; A:: One program loads a whole row as a block (masked), subtracts the max, exponentiates, divides by the sum and stores: one pass over memory.
- Q:: What does @triton.autotune do? ;; A:: Benchmarks a list of configurations (block sizes, num_warps, num_stages) per key such as input shape and caches the best.
- Q:: Name Triton's main IR levels. ;; A:: Triton IR (TTIR), TritonGPU IR (TTGIR, with layouts), LLVM IR, then PTX or AMDGCN.

## You can now…
- [ ] Write a Triton kernel with program IDs, offsets, masks, loads and stores.
- [ ] Write a Triton matmul with tl.dot and an FP32 accumulator.
- [ ] Use num_warps, num_stages and autotune sensibly.
- [ ] Write a fused softmax in Triton and explain why it's one pass.

## References
- P. Tillet, H. T. Kung, D. Cox, *Triton: An Intermediate Language and Compiler for Tiled Neural Network Computations*, MAPL 2019.
- Official Triton tutorials (vector add, fused softmax, matrix multiplication, fused attention).
- PyTorch Inductor documentation (Triton code generation).
