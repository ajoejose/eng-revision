---
title: "Parallel programming models"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Parallel programming models

> **Prereqs:** [CPU microarchitecture](../02-computer-architecture/04-ilp-ooo-vliw.md) · **Home of:** parallel programming models · **Used by:** [CUDA basics](03-cuda-basics.md), [Triton](05-triton.md), [AIE programming](07-aie-programming.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **compute kernel** is a function launched to run on many data elements on an accelerator; don't confuse it with the **OS kernel**.
- **Threads** (CPU): few, heavy, independent; synchronise with locks and atomics.
- **SIMD**: one instruction, many lanes in a vector register; **SIMT** (GPU): many threads grouped into warps that execute together but can diverge.
- **Dataflow** (AIE, FPGA): kernels connected by streams or buffers, running concurrently as data arrives.
- Higher-level models (OpenMP, Triton, SYCL, IRON) hide some details; performance still depends on understanding the model underneath.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *SIMD vs SIMT?* — SIMD: the programmer or compiler uses explicit vector instructions and registers. SIMT: you write scalar per-thread code and the hardware groups threads into warps that execute in lockstep.
2. *What is a compute kernel?* — A function launched over a grid of work items on an accelerator, as opposed to the operating-system kernel.
3. *How does a dataflow model differ from SIMT?* — Different kernels run concurrently on different hardware and pass data through streams or FIFOs, instead of one kernel running on all units at once.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Every accelerator exposes parallelism through a model. Knowing the four basic models lets you read any new one (Triton, SYCL, IRON, Pallas) as a mix of them, and explains why the same algorithm needs different code on CPU, GPU and NPU.

## Mental model
```
model      unit of work         who schedules           sync
threads    OS thread             OS / runtime            locks, atomics
SIMD       vector lane           compiler / you          none (lockstep)
SIMT       GPU thread in warp    hardware warp scheduler barriers in a block
dataflow   kernel on a core      data arrival            streams, buffers, locks
```
A modern chip nests them: a GPU is SIMT on top of SIMD-like warps; an AIE tile is a VLIW SIMD core inside a dataflow graph.

## Core concepts
- **Compute kernel**: a function launched over a grid of work items on an accelerator. Unrelated to the OS kernel.
- **Threads** (pthreads, `std::thread`, OpenMP, TBB): heavyweight, independent control flow, shared memory, explicit sync.
- **SIMD**: one instruction on a vector register (AVX-512: 16 FP32 lanes). Through auto-vectorisation, intrinsics or `std::simd`.
- **SIMT**: you write one thread; hardware runs 32 (NVIDIA warp) or 64 (AMD wavefront) in lockstep. Divergent branches serialise. Blocks share on-chip memory and barriers.
- **Block/tile model** (Triton, Pallas, CuTe DSL): you write per-block tensor ops; the compiler maps them to threads.
- **Dataflow** (AIE, FPGA, Cerebras): kernels as graph nodes, connected by streams or buffers; a kernel runs when its inputs are ready. Placement and routing are part of the program.
- **Bulk-synchronous** (MPI, collectives): compute, then communicate, then barrier, across devices.

## In my work
AIE programs combine three models: each core runs a VLIW SIMD kernel (SIMD), cores form a graph connected by object FIFOs (dataflow), and the host drives it through XRT (threads and queues). Thinking "SIMT" on an AIE leads to wrong designs: there's no hardware scheduler hiding latency, so double buffering must be explicit.

## Across the industry
| Platform | Model | How latency is hidden |
|---|---|---|
| CPU | threads + SIMD | out-of-order execution, caches |
| NVIDIA/AMD GPU | SIMT | many warps resident per SM/CU |
| TPU | XLA ops over systolic MXUs | compiler-scheduled pipelining |
| AIE / XDNA | dataflow + VLIW SIMD | explicit double buffering, DMA |
| Cerebras | dataflow per PE | data arrives as wavelets |

## Gotchas
- "Kernel" means two different things; say "compute kernel" when it matters.
- SIMT ≠ independent threads: divergence and memory coalescing decide speed.
- Dataflow deadlocks when buffer sizes or production/consumption rates mismatch.

## Recall
- Q:: Model used by AIE graphs? ;; A:: Dataflow.
- Q:: What is warp divergence? ;; A:: Threads in one warp following different branches, executed one after another.
- Q:: CPU directive-based parallel model? ;; A:: OpenMP.
- Q:: Main CPU thread synchronisation tools? ;; A:: Mutexes, condition variables, atomics.
- Q:: What does Triton abstract away? ;; A:: Individual threads: you program blocks.

## You can now…
- [ ] Classify any programming model as threads, SIMD, SIMT, tile or dataflow
- [ ] Explain how each platform hides memory latency
- [ ] Explain why AIE code needs explicit double buffering

## References
- Hennessy and Patterson, *Computer Architecture*, chapter 4
- NVIDIA CUDA C++ Programming Guide: programming model
- AMD mlir-aie IRON programming guide
