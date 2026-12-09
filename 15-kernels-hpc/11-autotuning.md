---
title: "Autotuning"
tier: brief
crash: 4w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Autotuning

> **Prereqs:** [optimisation method](01-optimization-method.md), [tiling and blocking](02-tiling-and-blocking.md) · **Home of:** autotuning · **Used by:** [Triton compiler](../14-mlir-ml-compilers/11-triton-compiler.md), [IREE, XLA and TVM](../14-mlir-ml-compilers/12-iree-xla-tvm.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Optimal kernel parameters (tile sizes, unroll, warps, stages, vector width) depend on shape and hardware, so **search** them.
- Approaches: exhaustive over a small space, random or evolutionary search, or **cost models** (analytical or learned) to prune.
- Triton's `@autotune`, TVM MetaSchedule, CUTLASS profilers and vendor libraries' heuristics all do this.
- Measure carefully (warm-up, median), cache results per shape, and keep a heuristic fallback for unseen shapes.
- Restrict the space with hardware constraints (shared memory, registers) to keep search cheap.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why can't one tile size be best for all shapes?* — Small or skinny matrices need small tiles for parallelism; large ones need large tiles for reuse; hardware limits shift the optimum too.
2. *How do you keep autotuning cheap?* — Prune with hardware constraints and a cost model, search near good defaults, and cache results by shape.
3. *What do you do for shapes never tuned?* — Use a heuristic or the nearest tuned shape's config.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
The best tile size for a 4096³ GEMM on an H100 isn't the best for a 64×4096 decode GEMV, or for the same GEMM on an MI300X. Interactions between caches, registers, occupancy and pipelining are too complex to predict exactly, so we measure candidates and keep the fastest.

## Mental model
```
search space (legal configs)  →  prune (hardware limits, cost model)  →  measure survivors  →  cache best per (shape, dtype, device)
```
Tuning is an experiment; treat timing like a measurement with noise.

## Core concepts
- **Knobs**: tile sizes (BLOCK_M/N/K), warps per block, pipeline stages, split-K, vector width, unroll, layouts, core counts (NPU), buffer depths.
- **Constraints prune**: shared memory = stages × (BM·BK + BK·BN) × bytes ≤ limit; registers per thread; AIE local memory (A + B + C tiles, double-buffered, ≤ 64 KB).
- **Search strategies**: exhaustive over a small grid; random search; evolutionary / simulated annealing; Bayesian optimisation; **learned cost models** trained on measurements (TVM MetaSchedule, Ansor's XGBoost model) to rank candidates before measuring.
- **Triton**:
```python
@triton.autotune(configs=[triton.Config({'BLOCK_M': 128, 'BLOCK_N': 128, 'BLOCK_K': 32}, num_warps=4, num_stages=3), ...],
                 key=['M', 'N', 'K'])
```
  Benchmarks each config the first time a new key appears; `prune_configs_by` drops illegal or unlikely ones.
- **Measurement hygiene**: warm-up runs, device synchronisation, many repetitions, median; flush L2 between runs if the real workload is cold; fixed clocks.
- **Deploy**: cache results (on disk or shipped with the library); heuristics or nearest-shape fallback for unseen shapes; offline tuning for known production shapes.

## In my work
NPU kernels have discrete, hardware-shaped knobs: tile shape per core, number of columns/rows used, ObjectFIFO depth, DMA burst patterns. The space is smaller than on GPUs but each compile can be slow, so pruning by local-memory and DMA-channel limits plus an analytical cost model (compute cycles vs DMA cycles per tile) matters more than raw search.

## Across the industry
| System | Approach |
|---|---|
| cuBLAS / hipBLASLt | heuristics + offline-tuned tables (+ runtime algo search APIs) |
| CUTLASS | profiler over template instances |
| Triton | `@autotune` per key |
| TVM | MetaSchedule with learned cost model |
| XLA GPU | autotunes GEMM/fusion configs, caches results |
| PyTorch Inductor | `max-autotune` mode benchmarks Triton/ATen choices |

## Gotchas
- Tuning on a warm cache, then running cold in production, picks the wrong config.
- Too many configs make first-call latency huge (JIT autotune on the critical path).
- A config can be fastest and wrong (e.g. split-K changing FP rounding); validate numerics too.
- Results don't transfer across driver/compiler versions reliably; re-tune after upgrades.

## Recall
- Q:: What does Triton autotune key on? ;; A:: Specified arguments such as problem sizes.
- Q:: TVM's autotuner? ;; A:: MetaSchedule.
- Q:: What is a learned cost model? ;; A:: A model trained on measurements to predict a config's runtime.
- Q:: Why cache tuning results? ;; A:: Tuning is expensive and results are reusable for the same shape and hardware.
- Q:: Key benchmarking practices? ;; A:: Warm-up, synchronisation, multiple runs, median.

## You can now…
- [ ] Define a search space and prune it with hardware limits
- [ ] Set up Triton autotune with sensible keys and configs
- [ ] Benchmark candidates with correct timing practice

## References
- Triton documentation: triton.autotune
- Chen et al., TVM (OSDI 2018) and Zheng et al., Ansor (OSDI 2020)
- NVIDIA CUTLASS profiler documentation
