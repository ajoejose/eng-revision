---
title: "Reductions and softmax"
tier: core
crash: 72h
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Reductions and softmax

> **Prereqs:** [numerics](../01-foundations/08-numerics.md), [CUDA basics](../12-parallel-programming/03-cuda-basics.md) · **Home of:** parallel reductions, online softmax · **Used by:** [FlashAttention](09-attention-and-flashattention.md), [normalisation](07-normalization.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Parallel reduction uses a **tree**: O(n) work, O(log n) steps. On GPUs: per-thread partial sums → **warp shuffles** (`__shfl_down_sync`) → shared memory across warps → one result per block.
- Softmax must be **numerically stable**: softmax(x)ᵢ = e^(xᵢ − m) / Σⱼ e^(xⱼ − m) with m = max(x), so exponentials never overflow.
- **Online softmax** finds the max and the sum in one pass: when the running max rises from m to m′, rescale the running sum by e^(m − m′).
- Softmax is **memory-bound**: the best kernel reads the input once and writes the output once, so fuse passes.
- Online softmax is the key idea that lets FlashAttention process keys and values in tiles.

**Must-know numbers and formulas**
- Online update: m′ = max(m, x); d′ = d · e^(m − m′) + e^(x − m′).
- Minimum traffic for softmax over N FP32 values: 8N bytes (read + write).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why subtract the max in softmax?* — e^x overflows for large x (FP32 above ~88). Subtracting the max makes every exponent ≤ 0 and gives the same result mathematically.
2. *Derive online softmax.* — Keep a running max m and sum d of e^(xᵢ − m). For a new x, set m′ = max(m, x); the old sum was relative to m, so rescale it: d′ = d · e^(m − m′) + e^(x − m′). At the end, outputs are e^(xᵢ − m)/d.
3. *How do you reduce within a warp without shared memory?* — Warp shuffles: each step adds the value from the lane `offset` away (offset = 16, 8, 4, 2, 1), so after 5 steps lane 0 holds the warp's sum.

</details>
<!-- p0:end -->

---

## Why it exists

Reductions (sum, max, mean) appear everywhere in ML: softmax denominators, normalisation statistics, loss computation, attention. They're awkward for parallel hardware because many values must combine into one, and they're memory-bound, so a naive multi-pass implementation wastes most of its time reading memory. Softmax adds a numerical trap: exponentials overflow unless you subtract the maximum first.

## Mental model

A knockout tournament: pair up players, winners advance, and after log₂(n) rounds one champion remains. Everyone in a round plays at the same time. Online softmax is a running scoreboard: when a new record arrives, you rescale everything you've already counted instead of starting over.

```
 Tree reduction of 8 values (3 steps):
   x0 x1 x2 x3 x4 x5 x6 x7
    \/   \/   \/   \/
    s01  s23  s45  s67      step 1
      \  /      \  /
      s0-3      s4-7         step 2
          \    /
          total              step 3
```

**Where the analogy breaks:** real hardware has a hierarchy (lanes in a warp, warps in a block, blocks in a grid), and each level combines in a different way.

## Core concepts

### 1. Parallel reduction structure (GPU)
1. **Per-thread partial sums** over many elements (grid-stride loop) so each thread does enough work.
2. **Warp-level reduction** with shuffles: `__shfl_down_sync` with offsets 16, 8, 4, 2, 1 adds values between lanes without shared memory.
3. **Block-level:** each warp's lane 0 writes to shared memory; one warp reduces those.
4. **Grid-level:** one result per block, combined with an atomic or a second small kernel.
Work is O(n), depth O(log n), and memory traffic is one read of the input.

### 2. Numerically stable softmax
softmax(x)ᵢ = e^(xᵢ − m) / Σⱼ e^(xⱼ − m), with m = max(x). Subtracting m makes every exponent ≤ 0, so nothing overflows (FP32 e^x overflows above ≈ 88.7), and the result is mathematically unchanged.

### 3. Online softmax (one pass for max and sum)
Keep a running max m and running sum d of e^(xᵢ − m). For each new x:
- m′ = max(m, x)
- d′ = d · e^(m − m′) + e^(x − m′)
The old sum was relative to the old max, so it's rescaled. After one pass you have both, and a second pass writes e^(xᵢ − m)/d. Two partial results (m₁, d₁) and (m₂, d₂) also merge with the same rule, which is what makes the algorithm parallel and tileable.

### 4. Running example
A row of 4096 FP32 values: naive softmax (max pass, exp-sum pass, normalise pass) reads the row three times and writes it once; the online version reads it twice (or once, if the row stays in registers or shared memory) and writes once. Softmax over a 4096 × 4096 FP32 matrix moves at least 128 MB, about 64 µs at 2 TB/s; anything much slower is doing extra passes.

### 5. Mapping rows to hardware
Short rows: one warp per row, values in registers. Long rows: one block per row with shared-memory reduction. Very long rows or decode-style shapes: split the row across blocks and merge partial (max, sum) pairs.

### 🔬 P2: More reduction techniques
- **Deterministic reductions:** fixed reduction order (no atomics) gives bit-identical results run to run, needed for debugging and some training setups.
- **Compensated (Kahan) summation** reduces error for long FP sums.
- **Welford** combines mean and variance in one stable pass ([normalisation](07-normalization.md)).

## In my work

On AIE, reductions across a vector use vector reduce intrinsics, and reductions across tiles can pass partial accumulators along the cascade or combine them in a memory tile. Prompts:
- How would you split a long row's softmax across several AIE tiles and merge the results?
- What changes when the input is int8 and the softmax uses a lookup table or polynomial for exp?

## Across the industry

| | CUDA | Triton | AIE | CPU |
|---|---|---|---|---|
| In-lane / vector step | per-thread loop | block ops (`tl.max`, `tl.sum`) | vector reduce intrinsics | SIMD horizontal ops |
| Cross-lane | warp shuffles | compiler-generated | within the vector unit | shuffles |
| Cross-unit | shared memory, atomics | multiple programs + combine | cascade or memory tile | threads + combine |

## Gotchas

- **Forgetting the max subtraction** overflows to Inf/NaN for large logits.
- **Atomics for everything** serialise and make results non-deterministic.
- **Low-precision accumulation:** sum BF16 or FP16 values in FP32.
- **Separate kernels for max, sum and normalise** triple memory traffic.

## Recall
- Q:: Work and depth of a tree reduction? ;; A:: O(n) work, O(log n) depth.
- Q:: Stable softmax formula? ;; A:: e^(xᵢ − max(x)) / Σⱼ e^(xⱼ − max(x)).
- Q:: Online softmax update for the running sum? ;; A:: d′ = d · e^(m − m′) + e^(x − m′), where m′ = max(m, x).
- Q:: Is softmax compute- or memory-bound? ;; A:: Memory-bound: few FLOPs per byte, so minimise passes over memory.
- Q:: Which CUDA intrinsic does a warp-level reduction use? ;; A:: __shfl_down_sync (or __shfl_xor_sync for a butterfly).
- Q:: Why fuse softmax with neighbouring ops? ;; A:: Each separate kernel reads and writes the whole tensor; fusing keeps data on-chip and removes those round trips.

## You can now…
- [ ] Write the structure of a fast GPU reduction.
- [ ] Derive the online softmax update and the merge rule for partial results.
- [ ] Estimate the minimum memory traffic for softmax and judge a measured time.
- [ ] Choose a row-to-hardware mapping for short and long rows.

## References
- M. Milakov, N. Gimelshein, *Online normalizer calculation for softmax*, 2018.
- M. Harris, *Optimizing Parallel Reduction in CUDA*, NVIDIA.
- Triton tutorial: fused softmax.
