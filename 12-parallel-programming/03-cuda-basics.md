---
title: "CUDA basics"
tier: core
crash: 72h
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# CUDA basics

> **Prereqs:** [GPU architecture](../11-accelerators/03-gpu-architecture.md), [parallel programming models](01-models-overview.md), [C++ language core](../06-cpp/01-language-core.md) · **Home of:** the CUDA programming model · **Used by:** [CUDA patterns](04-cuda-patterns.md), [kernels](../15-kernels-hpc/README.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A kernel launch creates a **grid of blocks**; each **block** of threads runs on one SM and can share memory and synchronise (`__syncthreads()`); threads are scheduled in **warps** of 32.
- Memory spaces: **registers** (per thread) → **shared memory** (per block, programmer-managed) → **global** (HBM via L2/L1); plus constant and local (spilled registers).
- **Coalescing**: consecutive threads should touch consecutive addresses so a warp's loads combine into few transactions.
- Shared memory has **32 banks** of 4 bytes; threads in a warp hitting different addresses in the same bank serialise (**bank conflict**). Pad arrays to avoid it.
- Block size is a multiple of 32 (often 128–256). Occupancy is limited by registers and shared memory; **streams** let copies and kernels overlap.

**Must-know numbers and formulas**
- Global index: `i = blockIdx.x * blockDim.x + threadIdx.x`.
- Warp = 32 threads; max 1024 threads per block; 32 shared-memory banks × 4 B.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is memory coalescing?* — When the 32 threads of a warp access a contiguous, aligned range, the hardware merges them into a few wide transactions. Strided or scattered access wastes bandwidth.
2. *How do you avoid shared-memory bank conflicts in a transpose?* — Pad the tile: declare `tile[32][33]` instead of `[32][32]`, so elements in a column fall in different banks.
3. *How do you choose a block size?* — A multiple of 32, usually 128–256; check occupancy against register and shared-memory use, then tune by measurement.

</details>
<!-- p0:end -->

---

## Why it exists

CUDA is the most widely used way to program accelerators, and nearly every kernel role outside AMD tests it, often by live coding. Even if you work through Triton or a compiler, CUDA's model (grids, blocks, warps, memory spaces) is the vocabulary everyone uses to discuss GPU performance.

## Mental model

A stadium card stunt. The organiser (host) hands out a plan; spectators are grouped into sections (blocks) that can whisper to each other (shared memory) and wait for each other (`__syncthreads`), and each row of 32 flips cards in unison (a warp). Sections can't coordinate with other sections during the stunt, so the plan must make each section independent.

```
 Host code                              Device
 cudaMalloc / cudaMemcpy ───────────►   global memory (HBM)
 kernel<<<grid, block>>>(args) ──────►  grid
                                         ├── block (0,0): threads 0..255 → 8 warps
                                         │      shared memory, __syncthreads()
                                         ├── block (1,0) …  (blocks run in any order)
 cudaDeviceSynchronize() ◄──────────    each thread: i = blockIdx.x*blockDim.x + threadIdx.x
```

**Where the analogy breaks:** blocks aren't all running at once; the hardware schedules as many as fit on the SMs and starts the rest as others finish, which is why blocks must not depend on each other.

## Core concepts

### 1. Kernels, grids, blocks, threads
A kernel is a `__global__` function launched with `<<<grid, block>>>`. Each thread computes its indices from `blockIdx`, `blockDim` and `threadIdx`. Blocks run independently in any order on any SM; threads within a block can share memory and synchronise. Use a **grid-stride loop** so one launch handles any size.

### 2. Memory spaces
| Space | Scope | Speed | Notes |
|---|---|---|---|
| Registers | thread | fastest | spills go to local memory |
| Shared memory | block | on-chip, ~registers-close | software-managed, 32 banks |
| Global | all | HBM via L2/L1 | needs coalescing |
| Constant | all, read-only | cached, broadcast | good when all threads read the same value |
| Local | thread | actually global memory | slow; caused by spills or big local arrays |

### 3. Coalescing and bank conflicts
Global loads: consecutive threads should read consecutive addresses (so a warp loads 128 contiguous bytes for 4-byte types). Shared memory: successive 4-byte words map to successive banks; if two lanes in a warp access different addresses in the same bank, the accesses serialise. Padding (e.g. `float tile[32][33]`) fixes column-access conflicts.

### 4. Synchronisation and atomics
`__syncthreads()` is a block-wide barrier (all threads must reach it; never put it in divergent code). Warp-level primitives (`__shfl_sync`, `__ballot_sync`) work within a warp. Atomics (`atomicAdd`) combine results across blocks but serialise under contention.

### 5. Launch configuration and occupancy
Block size: a multiple of 32, commonly 128–256. Check occupancy limits (registers per thread, shared memory per block) with the occupancy calculator or Nsight Compute, but tune by measurement.

### 6. Streams and the host side
Kernel launches and async copies are queued on **streams**; work in different streams can overlap (copy while computing). Errors are reported asynchronously; check `cudaGetLastError` and synchronise when debugging.

### Running example: vector add, then the first GEMM rung
```cpp
__global__ void add(const float* a, const float* b, float* c, int n) {
  for (int i = blockIdx.x * blockDim.x + threadIdx.x; i < n; i += gridDim.x * blockDim.x)
    c[i] = a[i] + b[i];   // coalesced: neighbouring threads touch neighbouring elements
}
```
The naive GEMM (one thread per output, looping over K) is the GPU's first rung; the [CUDA patterns](04-cuda-patterns.md) page adds shared-memory and register tiling.

### 🔬 P2: Beyond the basics
Cooperative groups, thread-block clusters and distributed shared memory (Hopper), CUDA graphs to cut launch overhead, unified memory and its page-fault costs, and the PTX memory model (scopes and fences).

## In my work

Prompts:
- Translate the vector-add example into AIE terms: what replaces the grid, the block and the warp?
- Why does an AIE kernel not need a grid-stride loop or occupancy tuning?

## Across the industry

| | CUDA | HIP (AMD) | SYCL / oneAPI | Metal | OpenCL |
|---|---|---|---|---|---|
| Kernel launch | `<<<grid, block>>>` | same syntax / hipLaunchKernelGGL | `parallel_for` with nd_range | compute command encoder | `clEnqueueNDRangeKernel` |
| Group of threads | block | block (workgroup) | work-group | threadgroup | work-group |
| SIMD group | warp (32) | wavefront (64/32) | sub-group | SIMD-group | sub-group |
| Shared memory | `__shared__` | `__shared__` (LDS) | local memory | threadgroup memory | local memory |

## Gotchas

- **`__syncthreads()` inside a branch** not all threads take: deadlock or undefined behaviour.
- **Timing without synchronising** measures launch, not execution.
- **Uncoalesced access** from row/column mix-ups in 2D indexing.
- **Silent errors:** an out-of-bounds write may not crash; run `compute-sanitizer`.

## Recall
- Q:: Formula for a thread's global 1D index? ;; A:: blockIdx.x * blockDim.x + threadIdx.x.
- Q:: What does __syncthreads() do? ;; A:: A barrier for all threads in a block; also makes their shared-memory writes visible to each other.
- Q:: What is local memory in CUDA? ;; A:: Per-thread memory that actually lives in global memory, used for register spills and large arrays: slow.
- Q:: What can share data within a block but not across blocks? ;; A:: Shared memory (and __syncthreads); blocks communicate only through global memory, atomics or cluster features.
- Q:: Why use multiple CUDA streams? ;; A:: Operations in different streams can overlap, e.g. a host-to-device copy with a kernel.
- Q:: How many shared-memory banks, and how wide? ;; A:: 32 banks, 4 bytes each (successive 32-bit words map to successive banks).

## You can now…
- [ ] Write a CUDA kernel with correct indexing and a grid-stride loop.
- [ ] Explain each memory space and when to use it.
- [ ] Explain coalescing and bank conflicts and fix a conflict with padding.
- [ ] Choose a block size and explain occupancy limits.
- [ ] Use streams to overlap copies and kernels.

## References
- NVIDIA, *CUDA C++ Programming Guide*.
- NVIDIA, *CUDA C++ Best Practices Guide*.
- D. Kirk, W. Hwu, *Programming Massively Parallel Processors* (4th ed.).
