---
title: "AI Engine architecture"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# AI Engine architecture

> **Prereqs:** [ILP and VLIW](../02-computer-architecture/04-ilp-ooo-vliw.md), [I/O, interrupts and DMA](../02-computer-architecture/11-io-interrupts-dma.md), [scratchpads vs caches](07-scratchpads-vs-caches.md), [dataflow taxonomy](02-dataflow-taxonomy.md) · **Home of:** AI Engine architecture · **Used by:** [XDNA](05-xdna-npu.md), [AIE programming](../12-parallel-programming/07-aie-programming.md), [MLIR-AIE](../14-mlir-ml-compilers/09-mlir-aie-iron-air.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The **AI Engine array** is a 2D grid of tiles. Each **compute tile** has a VLIW SIMD vector processor, program memory, local data memory and its own DMA.
- There are **no hardware caches**: data moves explicitly by DMA and stream switches, and the compiler decides placement and schedule at build time.
- Tiles exchange data through **shared memory with neighbours**, an **AXI-Stream switch network**, and **cascade** connections that pass accumulators directly between adjacent cores.
- **Locks** synchronise producers and consumers of a buffer (binary on first-generation AIE, counting semaphores on AIE-ML), which is how ping-pong double buffering works.
- **AIE-ML** (AIE2: VEK280, XDNA) adds **memory tiles** (larger shared buffers) and focuses on int8/int4/bf16; **shim tiles** connect the array to the NoC, PL and DDR.

**Must-know numbers and formulas**
- Local data memory per tile: 32 KB (AIE) vs 64 KB (AIE-ML); memory tile 512 KB (AIE-ML) (AMD AM009, AM020, UG1603).
- Program memory per tile: 16 KB (1024 × 128-bit instructions); AIE-ML: 256 int8 MACs/cycle per tile vs 128 on AIE.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does data get from DDR to a compute tile on AIE-ML?* — Shim tile DMA reads DDR → memory tile (stage, reshape, broadcast) → stream or DMA into compute tile local memory; results go back the same way. Each hop is programmed with buffer descriptors.
2. *How is an AIE tile different from a GPU SM?* — One VLIW core instead of many warps; no caches; latency hidden by compiler-scheduled DMA and double buffering, not by warp switching; placement and routing fixed at compile time.
3. *What do locks and ping-pong buffers achieve?* — Two buffers per operand: the DMA fills one while the core computes on the other. Locks make the consumer wait until a buffer is full and the producer wait until it's free, so transfer overlaps compute safely.

</details>
<!-- p0:end -->

---

## Why it exists

The AI Engine is AMD's spatial compute array, used in Versal devices and, in its AIE-ML form, in the XDNA NPU in Ryzen AI. It reaches high performance per watt by removing what CPUs and GPUs use to hide latency (caches, out-of-order execution, warp switching) and putting the responsibility on the compiler and programmer: explicit data movement, explicit synchronisation, and statically scheduled VLIW code. Knowing it well, and being able to compare it with GPUs and TPUs, is your strongest differentiator.

## Mental model

A grid of small workshops, each with one highly skilled worker who can do several things per tick (VLIW), a small private storeroom (local memory), a delivery robot (DMA), and doors to the neighbouring workshops. There's no central warehouse manager: the factory plan (the compiler) decides in advance who works on what, which goods travel where, and when.

```
          col 0        col 1        col 2      …
 row 3  [ tile ]─────[ tile ]─────[ tile ]       compute tiles: VLIW SIMD core,
 row 2  [ tile ]─────[ tile ]─────[ tile ]       program memory, local data memory,
 row 1  [ tile ]─────[ tile ]─────[ tile ]       DMA, locks, stream switch
 row 0  [ mem  ]     [ mem  ]     [ mem  ]       memory tiles (AIE-ML and later)
 shim   [ shim ]     [ shim ]     [ shim ]       interface to NoC / DDR / PL
           │ streams (AXI-Stream switch network), neighbour memory sharing,
           │ cascade links between adjacent cores
```

**Where the analogy breaks:** workshops can also read their neighbours' storerooms directly, and accumulators can be passed straight to the next worker over the cascade, which has no real-factory equivalent.

## Core concepts

### 1. The compute tile
- **VLIW SIMD processor:** each instruction bundles several operations (loads, stores, vector multiply-accumulate, scalar ops), scheduled by the compiler.
- **Vector and matrix units:** wide SIMD with large accumulator registers; AIE-ML supports int4/int8/int16/int32 and bf16 vectors (bf16 accumulates in FP32 `accfloat`); AIE-ML v2 adds FP8, FP16 and MX (mx4/mx6/mx9) types (AMD UG1603, UG1583).
- **Program memory** (16 KB) and **local data memory**: 32 KB on first-generation AIE, 64 KB on AIE-ML, split into banks.
- **DMA** for moving data between memory and streams, and **locks** for synchronisation.

### 2. Moving data
- **Neighbour shared memory:** a core can directly access the data memory of adjacent tiles, so a producer can write a buffer that a neighbour reads with no copy.
- **Stream switch network:** AXI-Stream connections routed between tiles (circuit-switched, or packet-switched to share links), configured at compile time.
- **Cascade:** a direct path passing accumulators from one core to the next, for splitting long reductions across tiles.
- **Memory tiles (AIE-ML and later):** larger shared buffers (512 KB in 16 banks) with their own DMAs that can reshape and broadcast data.
- **Shim tiles:** the array's interface to the NoC, DDR and programmable logic.

### 3. Synchronisation with locks
Locks protect buffers between producers and consumers. First-generation AIE has 16 locks per memory module, acquired and released with a value; AIE-ML uses semaphore locks with a 6-bit count, where acquire waits for (and subtracts) a value and release adds one (AMD intrinsics guides UG1583). Ping-pong buffering is two buffers plus locks: the producer acquires an empty buffer, fills it, releases it as full; the consumer acquires a full buffer, uses it, releases it as empty.

### 4. Static mapping
Placement of kernels, buffer allocation, stream routes, DMA programs and lock protocols are all fixed at compile time. Benefits: deterministic performance, no runtime scheduling hardware. Costs: dynamic shapes and irregular workloads are hard; compile times and mapping complexity are high.

### 5. AIE vs AIE-ML at a glance
| | AIE (e.g. VCK190) | AIE-ML / AIE2 (VEK280, XDNA) |
|---|---|---|
| Local data memory | 32 KB | 64 KB |
| Memory tiles | none | yes (512 KB each) |
| Locks | value-based acquire/release | 6-bit counting semaphores |
| Data type focus | int8/16/32, FP32 (bf16 via FP32 unit) | int4/int8/int16 and bf16 matrix math |

### Running example
An int8 GEMM tile on AIE-ML: memory tile broadcasts an A tile to a row of compute tiles and a B tile to a column; each compute tile double-buffers its inputs in 64 KB of local memory and accumulates a C block; partial results can pass along the cascade; the shim DMA returns results to DDR.

### 🔬 P2: Deeper details
Buffer-descriptor chaining and multi-dimensional DMA addressing, packet-switched vs circuit-switched streams, stream bandwidth per port vs memory bandwidth per tile, hardware event trace units and performance counters, and array partitioning between contexts.

## In my work

This page is your home ground. Prompts to answer in your own words, from public sources only:
- Explain end to end how one tile of a GEMM flows from DDR to an output buffer on AIE-ML, naming each DMA, buffer and lock.
- Which constraint usually limits AIE kernel performance in practice: local memory capacity, DMA bandwidth, or the core's II?
- Give a one-minute "AIE for GPU engineers" explanation.

## Across the industry

| | AMD AIE | NVIDIA SM | Google TPU TensorCore | Tenstorrent Tensix | Cerebras PE |
|---|---|---|---|---|---|
| Control | VLIW, static schedule | SIMT, dynamic warp scheduling | static (XLA), VLIW-like | 5 RISC-V cores + engines | dataflow-triggered |
| Local memory | 32/64 KB scratchpad | registers + shared memory | VMEM (MBs) | 1.5 MB SRAM per Tensix (Wormhole) | 48 KB per core (WSE-3) |
| Data movement | DMA + streams + neighbours | loads, cp.async, TMA | DMA, compiler-scheduled | NoC with packet routing | fabric between PEs |
| Latency hiding | double buffering | warp switching | pipelined DMA | double buffering | streaming |

## Gotchas

- **Assuming caches exist:** every byte must be placed and moved explicitly.
- **Forgetting the second buffer** in local-memory budgets.
- **Mismatched lock protocols** cause hangs, not crashes ([NPU hang runbook](../16-production-engineering/08-runbook-npu-hang.md)).
- **Mixing up AIE and AIE-ML details** (memory sizes, lock semantics, memory tiles).

## Recall
- Q:: What's inside an AIE compute tile? ;; A:: A VLIW SIMD vector processor, program memory, local data memory, a DMA engine, locks and a stream switch port.
- Q:: What is the cascade interface used for? ;; A:: Passing wide accumulator values directly from one core to the next, e.g. to split a long reduction across tiles.
- Q:: What do memory tiles add in AIE-ML? ;; A:: Larger on-array shared buffers for staging, reshaping and broadcasting data, reducing trips to DDR.
- Q:: What does a shim tile do? ;; A:: Interfaces the array with the rest of the system (NoC/DDR, programmable logic) through DMA and stream connections.
- Q:: Why does AIE need explicit data movement? ;; A:: It has no caches, so local memory is a software-managed scratchpad; DMA programs and buffer descriptors decide what is where and when.
- Q:: Lock behaviour difference between AIE and AIE-ML? ;; A:: First-generation AIE uses binary acquire/release locks with a value; AIE-ML uses semaphore locks with 6-bit counts.

## You can now…
- [ ] Describe a compute tile, a memory tile and a shim tile.
- [ ] Explain the four ways data moves in the array (DMA, streams, neighbour memory, cascade).
- [ ] Explain lock-based ping-pong buffering.
- [ ] Compare AIE with a GPU SM and a TPU TensorCore, including where analogies fail.
- [ ] State the main differences between AIE and AIE-ML.

## References
- AMD AM009, *Versal Adaptive SoC AI Engine Architecture Manual*.
- AMD AM020, *Versal Adaptive SoC AIE-ML Architecture Manual*.
- github.com/Xilinx/mlir-aie documentation and programming guide.
