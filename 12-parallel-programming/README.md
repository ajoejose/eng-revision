# Parallel programming

Part C — The ML domain · home of: what a compute kernel is, CUDA model, Triton model

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Parallel programming models](01-models-overview.md) | brief | 1w | what a compute kernel is (vs the OS kernel), SIMD vs SIMT vs dataflow vs threads |
| 02 | [CPU parallelism](02-cpu-parallelism.md) | brief | 4w | threads, OpenMP, intrinsics, thread pools |
| 03 | [CUDA basics](03-cuda-basics.md) | core | 72h | grid/block/warp, memory spaces, coalescing, bank conflicts, occupancy, streams |
| 04 | [CUDA patterns](04-cuda-patterns.md) | core | 1w | warp-shuffle reduction, scan, transpose, tiled shared-memory GEMM, softmax |
| 05 | [Triton](05-triton.md) | core | 72h | block programming model, masks, autotune, softmax, GEMM, FlashAttention forward |
| 06 | [HIP and ROCm](06-hip-and-rocm.md) | brief | 4w | CUDA ↔ HIP mapping, wave64, LDS, rocprof |
| 07 | [Programming the AI Engine](07-aie-programming.md) | core | 1w | AIE kernel API, dataflow graphs, IRON (public mlir-aie), buffer descriptors |
