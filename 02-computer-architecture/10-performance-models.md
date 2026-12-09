---
title: Performance models and the roofline
tier: core
crash: 72h
roles: [all]
status: draft          # stub → p0 → draft → reviewed
recall_score: null
last_tested: null
last_verified: null    # H100 and XDNA figures below still need checking against the datasheets
---

# Performance models and the roofline

> **Prereqs:** [Caches](05-caches.md), [Memory hierarchy](06-memory-hierarchy.md), [Linear algebra (GEMM FLOPs)](../01-foundations/06-linear-algebra-and-calculus.md)
> · **Home of:** roofline, arithmetic intensity, compute- vs memory-bound, Amdahl, Little's law
> · **Used by:** every kernel page in [15](../15-kernels-hpc/README.md), [LLM inference](../10-dl-fundamentals/09-llm-inference.md), napkin math

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A kernel is limited either by **compute** (FLOP/s) or by **memory bandwidth** (bytes/s). The roofline tells you which, before you write any code.
- **Arithmetic intensity (AI)** = FLOPs ÷ bytes moved from the memory level you care about. Low AI → memory-bound; high AI → compute-bound.
- **Ridge point** = peak FLOP/s ÷ peak bytes/s. If AI < ridge, you're memory-bound: optimise data movement (reuse, tiling, fusion, lower precision), not math.
- **Attainable performance** = min(peak compute, AI × bandwidth).
- **Amdahl:** the serial fraction *s* caps speed-up at 1/*s*. **Little's law:** bytes in flight = bandwidth × latency, which is why you need many outstanding loads.

**Must-know numbers and formulas**
- GEMM (M×K · K×N): FLOPs = **2·M·N·K**; minimum bytes = (MK + KN + MN) × bytes/element.
- Square FP32 GEMM, size N, each matrix read or written once: **AI = N/6** (N = 1024 → ≈171 FLOP/B).
- Square tile T held in fast memory (FP32): **AI ≈ T/4** FLOP/B per load from the slower level.
- Batch-1 LLM decode (matrix–vector, BF16 weights): **AI ≈ 1 FLOP/B**; at batch B, AI ≈ B.
- H100 SXM (BF16 dense ≈ 989 TFLOP/s, HBM ≈ 3.35 TB/s): **ridge ≈ 300 FLOP/B** (989 TFLOP/s and 3.35 TB/s from the NVIDIA datasheet).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Is LLM decode compute-bound or memory-bound, and why?* — Memory-bound at small batch: each weight is read once per token and used for one multiply-add per sequence, so AI ≈ batch size ≈ 1, far below a GPU's ridge (~300). Batching raises AI; the weight GEMMs become compute-bound once batch approaches the ridge, while attention over the KV cache stays memory-bound.
2. *Your kernel reaches 30% of peak FLOP/s. What do you check first?* — Compute its AI and place it on the roofline. If it sits on the bandwidth slope, it's at the memory limit already: raise AI (tiling, fusion, smaller data types). If it sits well below the roof, the problem is elsewhere: latency (not enough parallelism or loads in flight), poor vectorisation, or bank conflicts.
3. *Why does tiling make GEMM faster when it does the same FLOPs?* — It reuses each loaded element T times from fast memory, raising AI from ≈0.25 to ≈T/4 FLOP/B, which moves the kernel from the bandwidth slope to the compute roof.

</details>
<!-- p0:end -->

---

## Why it exists

Before optimising, you need to know what you're fighting. A kernel that is waiting on memory won't speed up if you make its math faster, and a kernel that is saturating the ALUs won't speed up if you prefetch better. Without a model, engineers try optimisations at random. The roofline (Williams, Waterman and Patterson, 2009) gives a bound on the best a kernel can do on a given machine using two hardware numbers and one property of the kernel.

## Mental model

A factory with a loading dock. The machines (ALUs) can process *P* units per second. The loading dock (memory bus) can bring in *B* crates per second. Each crate holds enough material for *I* units of work (the arithmetic intensity). Output is limited by whichever is slower: the machines, or the dock × material per crate.

```
 attainable
 FLOP/s  │                 ┌──────────────────── peak compute (flat roof)
         │                /│
         │               / │      compute-bound
         │              /  │      (fix: better math, use tensor units)
         │  memory-    /   │
         │  bound     /    │
         │  (fix:    /     │
         │  reuse)  /      │
         │         /  slope = bandwidth
         └────────/────────┴──────────────────────────► arithmetic intensity (FLOP/byte)
                        ridge = peak compute ÷ bandwidth
```

**Where the analogy breaks:** real machines have several docks (L1, L2, DRAM, PCIe), each with its own bandwidth, so there is one slope per memory level, and the tightest one wins. The roofline is also an upper bound: it says nothing about latency, synchronisation or instruction overheads, which can keep you well below the roof.

## Core concepts

### 1. Arithmetic intensity
AI = (operations performed) ÷ (bytes moved between the compute and a chosen memory level). The level matters: the same kernel has a different AI with respect to DRAM than with respect to L2, because caches filter traffic. Count bytes that actually cross that boundary, not bytes the code references.

### 2. The roofline bound
Attainable = min(peak FLOP/s, AI × bandwidth). The **ridge point** AI\* = peak ÷ bandwidth is the minimum intensity needed to reach peak compute. Modern accelerators have very high ridges (hundreds of FLOP/B) because compute has grown much faster than memory bandwidth. That is the root reason ML kernel work is mostly about data movement.

### 3. Running example: one GEMM, three versions
Use the repo's canonical CPU size: M = N = K = 1024, FP32, on an **example machine** with 1 TFLOP/s peak and 50 GB/s DRAM (ridge = 20 FLOP/B).

| Version | What happens | AI (vs DRAM) | Roofline limit | Time |
|---|---|---|---|---|
| Naive, no reuse | each multiply-add loads one A and one B element (8 B for 2 FLOPs) | 0.25 | 0.25 × 50 GB/s = 12.5 GFLOP/s | ≈ 172 ms |
| Tiled, T = 128 | each element loaded into fast memory once per tile, reused T times | ≈ 32 | min(1000, 32 × 50) = 1000 GFLOP/s | ≈ 2.1 ms |
| Ideal (each matrix touches DRAM once) | 12.6 MB moved for 2.15 GFLOP | ≈ 171 | 1000 GFLOP/s | ≈ 2.1 ms |

Total work is 2 × 1024³ ≈ 2.15 GFLOP in every row. Only the bytes change. Tiling by T gives AI ≈ T/4, so a tile of about 80 or more is needed to cross this machine's ridge of 20. (In practice caches give the naive version some accidental reuse, so it measures faster than the worst case; [the GEMM capstone](../15-kernels-hpc/12-gemm-naive-to-peak.md) measures the real numbers.)

### 4. The same model for LLM decode
At batch 1, a layer with an 8192 × 8192 BF16 weight does 2·d² FLOPs and reads 2·d² bytes: AI ≈ 1. On an H100-class GPU (ridge ≈ 300) that is deep in memory-bound territory: the 134 MB of weights take ≈ 40 µs to stream at 3.35 TB/s, while the math would take well under 1 µs. Batch B reuses each weight B times, so AI ≈ B. This is why serving systems batch requests ([LLM inference](../10-dl-fundamentals/09-llm-inference.md)).

### 5. Amdahl's law and Gustafson's law
If a fraction *s* of the work is serial, speed-up on *n* units is 1 ÷ (s + (1 − s)/n) and can never exceed 1/s. With 10% serial work, even infinite hardware gives at most 10×. On an NPU, "serial" often means host-side work: kernel launches, data layout conversion, synchronisation. Gustafson's law is the optimistic counterpart: if the problem grows with the machine, the parallel part dominates.

### 6. Little's law
Bytes in flight = bandwidth × latency. To sustain 50 GB/s with 100 ns memory latency you need 5 KB outstanding, about 78 cache lines of 64 B at once. One thread issuing one load at a time can't do that, so hardware relies on many threads (GPUs), out-of-order execution and prefetchers (CPUs), or explicit DMA queues (NPUs). If you sit below the bandwidth slope, insufficient parallelism is often why.

### 🔬 P2: Hierarchical and instruction rooflines
- **Hierarchical roofline:** one slope per level (L1, L2/shared memory, HBM, PCIe/NVLink). Plot one point per level for the same kernel; the level whose point lies on its own slope is the bottleneck.
- **Instruction and precision roofs:** separate flat roofs for scalar, SIMD and tensor-core peaks, and for each data type. A kernel can be "compute-bound" on the scalar roof while far below the tensor roof.
- **Energy roofline:** the same idea with joules per FLOP and per byte. Moving data off-chip costs far more energy than computing on it ([Energy and power](13-energy-and-power.md)).

## In my work

The AI Engine array is the roofline story made explicit. Each tile computes only from its own small local memory (32 KB on first-generation AIE, 64 KB on AIE-ML), and every byte gets there by explicit DMA from memory tiles or the shim (sources: AMD AM009 and AM020). So the tiling decision that a GPU's cache makes partly for you is the programmer's or compiler's job on AIE: choose tile sizes so the data stays resident long enough to reach compute-bound, and double-buffer so DMA overlaps compute.

Prompts to answer in your own words:
- Why does an explicitly managed memory hierarchy make the roofline easier to reason about but harder to reach?
- What happens to AI when the operands are int8 instead of bf16?
- Which roofline level is the bottleneck for a model whose weights don't fit in the array and must stream from DDR every inference?

## Across the industry

| | CPU | NVIDIA GPU | Google TPU | AMD AIE / XDNA |
|---|---|---|---|---|
| Fast memory near compute | L1/L2 caches (hardware-managed) | registers + shared memory (software-managed) and L1/L2 | VMEM (software-managed via the compiler) | tile local memory + memory tiles (software-managed) |
| Who chooses tiles | programmer/BLAS; caches help | programmer, CUTLASS, Triton | the XLA compiler | programmer / MLIR-AIE compiler |
| How bandwidth is overlapped | OoO + prefetchers | many warps, async copies (cp.async, TMA) | DMA, pipelined by the compiler | DMA with buffer descriptors, ping-pong buffers |
| Typical ridge | tens of FLOP/B | hundreds of FLOP/B | hundreds of FLOP/B | depends on whether data is in tile memory or streamed from DDR |

## Gotchas

- **Counting referenced bytes instead of moved bytes.** AI depends on actual traffic at a memory level. Caches, tiling and fusion all change it; measure with counters when you can ([perf](../09-debugging-profiling/04-perf-and-profiling.md)).
- **Using the wrong roof.** Tensor-core peak is irrelevant for an FP32 scalar kernel. Pick the roof the kernel can actually use.
- **Marketing peaks.** Datasheet peaks often assume sparsity, boost clocks or a narrower data type. Use dense, sustained figures, and better, measure your own peak with a microbenchmark.
- **The roofline is a bound, not a prediction.** Being under both roofs means something else is wrong: latency, launch overhead, load imbalance, synchronisation.
- **FLOPs vs operations.** One multiply-add counts as 2 FLOPs. "TOPS" for int8 counts operations the same way.

## Recall
- Q:: Define arithmetic intensity. ;; A:: FLOPs performed ÷ bytes moved to or from a chosen memory level (count actual traffic, not references).
- Q:: Write the roofline formula for attainable performance. ;; A:: min(peak FLOP/s, AI × bandwidth).
- Q:: What is the ridge point and what does it tell you? ;; A:: Peak FLOP/s ÷ bandwidth: the minimum AI a kernel needs to be able to reach peak compute. Below it the kernel is memory-bound.
- Q:: FLOPs of an M×K by K×N GEMM? ;; A:: 2·M·N·K (each multiply-add is 2 FLOPs).
- Q:: Arithmetic intensity of a square FP32 GEMM of size N with ideal reuse? ;; A:: 2N³ ÷ (3N² × 4 B) = N/6 FLOP/B (≈171 for N = 1024).
- Q:: How does tiling with square tiles of size T change GEMM's AI (FP32)? ;; A:: From ≈0.25 FLOP/B (no reuse) to ≈T/4 FLOP/B, because each loaded element is reused T times.
- Q:: Why is batch-1 LLM decode memory-bound? ;; A:: Each weight is read once and used in one multiply-add, so AI ≈ 1 FLOP/B, far below a GPU ridge of ~300. AI grows roughly with batch size.
- Q:: State Amdahl's law and its limit. ;; A:: Speed-up = 1 ÷ (s + (1−s)/n); it can never exceed 1/s, where s is the serial fraction.
- Q:: State Little's law for memory and why it matters. ;; A:: Bytes in flight = bandwidth × latency. Sustaining bandwidth needs many outstanding requests: threads, OoO, prefetchers or DMA queues.
- Q:: A kernel sits well below both roofs. Name three likely causes. ;; A:: Not enough parallelism or loads in flight (latency-bound), launch or synchronisation overhead, poor vectorisation or bank conflicts, load imbalance.

## You can now…
- [ ] Compute AI for GEMM, an elementwise op and a GEMV from first principles.
- [ ] Find a machine's ridge point and say whether a kernel is compute- or memory-bound.
- [ ] Explain why tiling, fusion and lower precision help memory-bound kernels.
- [ ] Explain decode vs prefill behaviour with the roofline.
- [ ] Use Amdahl's and Little's laws to explain a speed-up ceiling or a bandwidth shortfall.

## Lab
[`labs/gemm`](../labs/gemm/README.md): time the naive and tiled GEMM at N = 1024, compute the achieved GFLOP/s, and place both points on your own machine's roofline.

## References
- S. Williams, A. Waterman, D. Patterson, *Roofline: An Insightful Visual Performance Model for Multicore Architectures*, CACM 2009.
- NVIDIA H100 datasheet (peak BF16 and HBM bandwidth), AMD AM009/AM020 (AI Engine and AIE-ML architecture manuals).
- Hennessy & Patterson, *Computer Architecture: A Quantitative Approach*, chapter on memory hierarchy.
