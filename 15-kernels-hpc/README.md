# Kernels and HPC

Part C — The ML domain · home of: kernel optimisation method

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [The optimisation method](01-optimization-method.md) | core | 72h | measure → roofline → find the bottleneck → fix → verify |
| 02 | [Tiling and blocking for kernels](02-tiling-and-blocking.md) | core | 1w | cache, shared-memory and register tiling; choosing tile sizes |
| 03 | [Vectorisation and register blocking](03-vectorization-and-registers.md) | core | 1w | micro-kernels, register pressure vs occupancy, intrinsics |
| 04 | [Data movement and double buffering](04-data-movement.md) | core | 72h | layouts, packing, double buffering, async copies (cp.async, TMA), AIE ping-pong and BD chains |
| 05 | [Elementwise ops and fusion](05-elementwise-and-fusion.md) | brief | 4w | memory-bound kernels, fusion, epilogues |
| 06 | [Reductions and softmax](06-reductions-and-softmax.md) | core | 72h | tree reductions, warp shuffles, online softmax |
| 07 | [LayerNorm and RMSNorm](07-normalization.md) | brief | 4w | Welford, fused norms |
| 08 | [Convolution kernels](08-convolution.md) | brief | 4w | direct, im2col, Winograd, depthwise |
| 09 | [Attention and FlashAttention](09-attention-and-flashattention.md) | core | 72h | tiling with online softmax, FA2/FA3 ideas, FlashDecoding (split-KV), paged attention kernels |
| 10 | [Quantised kernels](10-quantized-kernels.md) | core | 1w | int8/int4 GEMM, zero points, accumulation width, W4A16, block-scaled GEMM |
| 11 | [Autotuning](11-autotuning.md) | brief | 4w | search spaces, cost models, Triton autotune |
| 12 | [GEMM from naive to peak (capstone)](12-gemm-naive-to-peak.md) | core | 72h | every earlier technique applied to one GEMM, with numbers at each step; CPU, GPU and AIE views |
