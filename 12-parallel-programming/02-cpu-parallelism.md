---
title: "CPU parallelism"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# CPU parallelism

> **Prereqs:** [models overview](01-models-overview.md), [concurrency library](../06-cpp/11-concurrency-library.md), [SIMD and vector](../02-computer-architecture/09-simd-and-vector.md) · **Home of:** CPU parallel programming · **Used by:** [GEMM: naive to peak](../15-kernels-hpc/12-gemm-naive-to-peak.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Combine **threads** across cores with **SIMD** within each core for full CPU throughput.
- **OpenMP** parallelises loops with pragmas (`#pragma omp parallel for`, `reduction`, `schedule`); **thread pools** (or TBB) for task parallelism.
- Intrinsics (`_mm256_fmadd_ps`, NEON `vfmaq_f32`) when the compiler won't vectorise.
- Watch for false sharing, load imbalance, NUMA placement and memory bandwidth saturation.
- Bandwidth-bound loops stop scaling once memory bandwidth is saturated, often well before all cores are used.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why does a memory-bound loop stop scaling with more threads?* — All threads share the memory bandwidth; once it's saturated, extra cores only wait.
2. *What does schedule(dynamic) do in OpenMP?* — Hands out loop chunks on demand, balancing uneven iteration costs at some scheduling overhead.
3. *How do you avoid false sharing in per-thread counters?* — Pad each counter to its own cache line, or accumulate locally and combine at the end.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
CPUs still run reference implementations, pre/post-processing, compilers themselves and many inference workloads. Peak CPU throughput = cores × SIMD width × FMA units × frequency, and you only reach it by using threads and SIMD together.

## Mental model
```
peak FP32 = cores × (SIMD lanes × 2 FLOP per FMA × FMA units) × GHz
e.g. 16 cores × (8 lanes × 2 × 2 FMA units) × 3 GHz ≈ 1.5 TFLOP/s (AVX2)
```
Threads multiply by cores, SIMD by lanes, until memory bandwidth (~50–100 GB/s on a desktop, several hundred on servers) caps it.

## Core concepts
- **OpenMP**:
```cpp
#pragma omp parallel for reduction(+:sum) schedule(static)
for (int i = 0; i < n; ++i) sum += a[i] * b[i];
#pragma omp parallel for collapse(2)     // nested loops
#pragma omp simd                          // ask for vectorisation
```
  `schedule(static)` for uniform work, `dynamic`/`guided` for imbalanced; `OMP_NUM_THREADS`, `OMP_PROC_BIND=close`, `OMP_PLACES=cores` for pinning.
- **Task parallelism**: thread pools, TBB (`parallel_for`, flow graph), `std::execution::par` algorithms, OpenMP tasks.
- **SIMD**: auto-vectorisation; intrinsics (`_mm256_fmadd_ps`, `_mm512_dpbusd_epi32` VNNI for int8, NEON `vfmaq_f32`, SVE); portable libraries (Highway, xsimd, `std::simd`).
- **Matrix extensions**: Intel AMX (tile registers, BF16/INT8), Arm SME; used by oneDNN and PyTorch CPU paths.
- **Pitfalls**: **false sharing** (threads write different variables on one 64-byte line → pad/align to cache lines), load imbalance, oversubscription (nested parallel regions), NUMA (first-touch allocation places pages on the node that touches them first), memory-bandwidth saturation.
- **Scaling check**: plot speedup vs threads; a plateau well below core count means bandwidth-bound.

## In my work
Host reference implementations (used to validate NPU outputs) need to be fast enough to test large models: an OpenMP-parallel, vectorised reference GEMM runs tests in seconds instead of minutes. The [GEMM lab](../labs/gemm/README.md) shows the tiled version; adding `#pragma omp parallel for` over output tiles is the next step.

## Across the industry
| Library | CPU parallelism |
|---|---|
| oneDNN | JIT AVX-512/AMX kernels, OpenMP/TBB threading |
| OpenBLAS, BLIS | hand-tuned micro-kernels + threading |
| PyTorch CPU | ATen parallel_for (OpenMP), oneDNN, Inductor C++ codegen |
| llama.cpp | hand-written SIMD per ISA, thread pool |

## Gotchas
- Parallel FP reductions change results run to run unless the order is fixed.
- `#pragma omp parallel for` on a loop with a carried dependence gives wrong results silently.
- Hyper-threads share FMA units; compute-bound code may not gain from them.

## Recall
- Q:: OpenMP pragma for a parallel sum? ;; A:: #pragma omp parallel for reduction(+:sum).
- Q:: What is TBB? ;; A:: Intel's Threading Building Blocks, a task-parallel C++ library.
- Q:: Why pin OpenMP threads? ;; A:: Stable placement, cache locality and NUMA locality.
- Q:: Intrinsic family for AVX2 FMA? ;; A:: _mm256_fmadd_ps.
- Q:: Load imbalance fix? ;; A:: Dynamic or guided scheduling, or finer-grained tasks.

## You can now…
- [ ] Compute a CPU's peak FLOP/s from its specs
- [ ] Parallelise loops with OpenMP reductions, scheduling and pinning
- [ ] Detect and fix false sharing and NUMA problems

## References
- OpenMP API specification and examples (openmp.org)
- Intel Intrinsics Guide
- Arm NEON/SVE intrinsics reference
- Ulrich Drepper, What Every Programmer Should Know About Memory (2007)
