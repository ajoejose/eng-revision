# Numbers to memorise

> Hardware figures checked against vendor datasheets and docs in Dec 2026 (NVIDIA, AMD, Google Cloud, AMD AM020/UG1603). Peaks are dense (no sparsity) unless stated.
> Formulas are exact; hardware figures are approximate, dense (no sparsity), and change between SKUs.

## Formulas

| What | Formula | Example |
|---|---|---|
| GEMM FLOPs (M×K · K×N) | 2·M·N·K | 1024³ GEMM = 2.15 GFLOP |
| Arithmetic intensity | FLOPs ÷ bytes moved | square FP32 GEMM: N/6 |
| Roofline | min(peak, AI × bandwidth) | — |
| Ridge point | peak FLOP/s ÷ bandwidth | H100: ≈ 300 FLOP/B |
| Tiled GEMM AI (FP32, tile T) | ≈ T/4 FLOP/B | T = 128 → 32 |
| Transformer params per layer | ≈ 12·d² (4d² attention + 8d² MLP with 4× FFN) | rough; GQA and SwiGLU change it |
| Inference FLOPs per token | ≈ 2 × params | 70B → 140 GFLOP/token |
| Training FLOPs | ≈ 6 × params × tokens | 7B on 1T tokens ≈ 4.2 × 10²² |
| KV cache bytes per token | 2 × layers × kv_heads × head_dim × bytes | Llama-3-70B, BF16: 320 KB/token |
| Decode time per token (memory-bound) | weight bytes per GPU ÷ HBM bandwidth | 70B BF16 on 2 GPUs: ≈ 21 ms |
| Ring all-reduce time | 2(n−1)/n × size ÷ per-link bandwidth | 1 GB on 8 GPUs at 450 GB/s ≈ 3.9 ms |
| Amdahl | speed-up ≤ 1 ÷ (s + (1−s)/n) | 10% serial → max 10× |
| Little's law | bytes in flight = bandwidth × latency | 50 GB/s × 100 ns = 5 KB |

## Latency ladder (orders of magnitude, CPU-class)

| Event | Time | Cycles at ~3 GHz |
|---|---|---|
| Register / ALU op | < 1 ns | 1 |
| L1 hit | ~1 ns | ~4–5 |
| L2 hit | ~3–5 ns | ~12–15 |
| L3 hit | ~10–20 ns | ~40–60 |
| DRAM | ~80–100 ns | ~250–300 |
| Branch mispredict | ~5 ns | ~15–20 |
| Mutex lock/unlock, uncontended | ~20 ns | — |
| Context switch | ~1–5 µs | — |
| PCIe round trip | ~1 µs | — |
| GPU kernel launch | ~3–10 µs | — |
| NVMe read | ~10–100 µs | — |

## Number formats (sign / exponent / mantissa bits)

| Format | Bits | Layout | Notes |
|---|---|---|---|
| FP32 | 32 | 1 / 8 / 23 | |
| TF32 | (19 used) | 1 / 8 / 10 | a tensor-core **compute mode**, stored as FP32 |
| FP16 | 16 | 1 / 5 / 10 | max 65504 |
| BF16 | 16 | 1 / 8 / 7 | FP32's range, less precision |
| FP8 E4M3 | 8 | 1 / 4 / 3 | OCP max 448; FNUZ variant differs |
| FP8 E5M2 | 8 | 1 / 5 / 2 | wider range, for gradients |
| FP4 E2M1 | 4 | 1 / 2 / 1 | max 6; MXFP4 = E8M0 (power-of-two) scale per 32 values; NVFP4 = E4M3 scale per 16 values + FP32 per-tensor scale |
| INT8 | 8 | — | −128…127; accumulate in INT32 |

## Hardware (dense peaks)

| Device | BF16 TFLOP/s | FP8 TFLOP/s | Memory | Bandwidth | Ridge (BF16, FLOP/B) |
|---|---|---|---|---|---|
| NVIDIA H100 SXM | 989 | 1,979 | 80 GB HBM3 | 3.35 TB/s | ~295 |
| NVIDIA B200 | 2,250 | 4,500 (FP4: 9,000) | 180 GB usable HBM3e (192 GB nominal) | 8 TB/s | ~280 |
| AMD MI300X | 1,307 | 2,615 | 192 GB HBM3 | 5.3 TB/s | ~245 |
| Google TPU v5e | 197 | — | 16 GB HBM | 819 GB/s | ~240 |
| Google TPU v5p | 459 | 459 (listed) | 95 GB HBM | 2.77 TB/s | ~165 |
| Google TPU v6e (Trillium) | 918 | — | 32 GB HBM | 1.6 TB/s | ~575 |
| AMD XDNA2 NPU (Ryzen AI 300) | up to 50 TOPS (marketed) | — | shared LPDDR5X | ~120–128 GB/s (128-bit) | — |
| AIE-ML tile | 256 int8 MACs/cycle | — | 64 KB local + 512 KB per memory tile | — | — |

| Link | Bandwidth |
|---|---|
| NVLink 4 (H100) | 900 GB/s per GPU total (450 each way) |
| NVLink 5 (Blackwell) | 1.8 TB/s per GPU total |
| PCIe 5.0 x16 | ~64 GB/s each way (128 GB/s total) |
| TPU v5p ICI | 1,200 GB/s bidirectional per chip |

## Energy (Horowitz, 45 nm, ISSCC 2014; the ratios are what matter)

| Operation | Energy |
|---|---|
| 32-bit integer add | ~0.1 pJ |
| 32-bit float multiply | ~3.7 pJ |
| 32-bit read from small (8 KB) SRAM | ~5 pJ |
| 32-bit read from DRAM | ~640 pJ (≈ 170× an FP multiply) |
