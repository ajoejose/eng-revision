# Napkin-math drills

Do each on paper in under 3 minutes, then open the worked answer. Formulas are in [numbers.md](numbers.md). Hardware figures are from vendor datasheets (checked Dec 2026).

**1. Is a 4096 × 4096 × 4096 BF16 GEMM compute- or memory-bound on an H100?**
<details><summary>Answer</summary>

FLOPs = 2 × 4096³ ≈ 1.37 × 10¹¹. Minimum bytes = 3 × 4096² × 2 ≈ 101 MB. AI ≈ 1365 FLOP/B, far above the ridge (~300), so compute-bound. Ideal time ≈ 1.37e11 ÷ 989e12 ≈ 0.14 ms.
</details>

**2. How big is the KV cache for Llama-3-70B at 8k context, batch 1, BF16?** (80 layers, 8 KV heads, head_dim 128)
<details><summary>Answer</summary>

Per token: 2 × 80 × 8 × 128 × 2 B = 327,680 B ≈ 320 KB. × 8192 tokens ≈ 2.7 GB per sequence. At batch 32, ≈ 86 GB: the KV cache, not the weights, limits batch size.
</details>

**3. Best-case decode speed for a 70B BF16 model on 2 × H100 (tensor parallel), batch 1?**
<details><summary>Answer</summary>

Weights = 140 GB, 70 GB per GPU. Each token reads all of them once: 70 GB ÷ 3.35 TB/s ≈ 21 ms per token → ≈ 48 tokens/s upper bound, before communication and KV reads. With 8 GPUs: ≈ 5 ms → ≈ 190 tokens/s.
</details>

**4. Prefill time for a 2048-token prompt on the same 70B model, 2 × H100 at 50% utilisation?**
<details><summary>Answer</summary>

FLOPs ≈ 2 × 70e9 × 2048 ≈ 2.9 × 10¹⁴. Available ≈ 2 × 0.5 × 989 TFLOP/s ≈ 989 TFLOP/s. Time ≈ 0.29 s. Prefill is compute-bound; decode is memory-bound.
</details>

**5. Training compute for a 7B model on 1T tokens? Days on 1024 H100s at 40% utilisation?**
<details><summary>Answer</summary>

6 × 7e9 × 1e12 = 4.2 × 10²² FLOP. Throughput ≈ 1024 × 0.4 × 989e12 ≈ 4.05 × 10¹⁷ FLOP/s. Time ≈ 1.04 × 10⁵ s ≈ 1.2 days.
</details>

**6. Ring all-reduce of 1 GB of gradients across 8 GPUs with 450 GB/s per direction?**
<details><summary>Answer</summary>

2(n−1)/n × size ÷ bandwidth = 1.75 × 1 GB ÷ 450 GB/s ≈ 3.9 ms, plus latency terms. Overlapping it with the backward pass hides most of it.
</details>

**7. Does a 7B INT8 model fit and run fast on a laptop NPU sharing ~100 GB/s LPDDR5X?** (Ryzen AI 300 peaks at ≈120–128 GB/s)
<details><summary>Answer</summary>

Weights ≈ 7 GB, so it fits in a 16–32 GB laptop. Decode reads 7 GB per token: ≈ 70 ms per token at 100 GB/s → ≈ 14 tokens/s upper bound. Memory bandwidth, not the NPU's TOPS, sets the speed. INT4 halves the bytes: ≈ 35 ms per token → ≈ 28 tokens/s.
</details>

**8. A softmax over a 4096 × 4096 FP32 matrix takes 1 ms on a GPU with 2 TB/s. Is it good?**
<details><summary>Answer</summary>

Minimum traffic: read 64 MB + write 64 MB = 128 MB → 64 µs at 2 TB/s. 1 ms is ~15× too slow: likely multiple passes over memory (separate max, sum and normalise kernels). Fuse into one pass with online softmax.
</details>
