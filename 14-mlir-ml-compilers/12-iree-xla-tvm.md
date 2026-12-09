---
title: "IREE, XLA and TVM"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# IREE, XLA and TVM

> **Prereqs:** [lowering pipeline](05-lowering-pipeline.md), [graph-level optimisations](08-graph-level-optimizations.md) · **Home of:** IREE, XLA and TVM compared · **Used by:** [data tiling and ukernels](15-data-tiling-and-ukernels.md), [software stacks](../17-industry-landscape/02-software-stacks.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **IREE**: an MLIR-based end-to-end compiler and runtime (StableHLO/TOSA/torch → executables for CPU, GPU, Vulkan and accelerators), with **dispatch regions**, data tiling and microkernels.
- **OpenXLA/XLA**: compiles StableHLO/HLO for TPUs, GPUs and CPUs; fusion-heavy; sharding is moving from **GSPMD** to **Shardy**, an MLIR-based partitioner that JAX now uses by default.
- **TVM**: Relax (graph IR) + TensorIR (loop-level IR) with automatic scheduling (MetaSchedule); the legacy Relay, AutoTVM and Ansor components have been phased out in favour of this flow.
- Common themes: graph capture → fusion into kernels → tiling/scheduling per target → runtime.
- Differences: how much is search vs heuristics, runtime design, and how hardware back ends plug in.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Compare IREE, XLA and TVM in one line each.* — IREE: MLIR-native compiler plus a lightweight runtime for many targets. XLA: production compiler for TPUs and GPUs with strong fusion and sharding. TVM: tensor compiler with schedule search, popular for diverse edge hardware.
2. *What is a dispatch region in IREE?* — A group of fused ops compiled into one executable kernel, scheduled by the runtime.
3. *What does GSPMD do?* — Partitions a single-device program across many devices from sharding annotations, inserting the needed collectives.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
These three are the most-cited end-to-end ML compilers outside vendor stacks. Interviewers use them as shared reference points: "how would IREE handle this?", "what does XLA fuse?". Each makes different bets on search vs heuristics and on runtime design.

## Mental model
All three follow the same skeleton; they differ in IR and policy:
```
capture graph → graph opts + fusion → partition into kernels → per-kernel tiling/scheduling → codegen → runtime
IREE:  stablehlo/tosa/torch → flow (dispatch regions) → stream (async, memory) → hal (devices) → codegen
XLA:   StableHLO → HLO passes, fusion → SPMD partitioning (Shardy) → per-backend emitters (TPU, GPU via Triton/LLVM)
TVM:   Relax (graph) → TensorIR (loops) → MetaSchedule search → codegen
```

## Core concepts
**IREE** (MLIR end to end):
- **Dispatch regions**: fused groups of ops that become one kernel ("dispatch").
- **stream** dialect models async execution and memory lifetimes; **hal** dialect is the hardware abstraction (buffers, command buffers, executables).
- **Data tiling and encodings**: pack operands into target-friendly layouts once, then use microkernels (ukernels) for matmul.
- Lightweight runtime, targets CPU, Vulkan/SPIR-V, CUDA, ROCm, Metal and custom accelerators via HAL drivers.

**XLA / OpenXLA**:
- Aggressive **fusion** (elementwise into producers/consumers, reductions) on HLO.
- **Sharding**: user annotates a few tensors; the partitioner propagates and inserts collectives. Shardy (MLIR-based) replaces GSPMD and is JAX's default.
- TPU back end is the original target; GPU back end uses LLVM and Triton for fusions and matmuls.

**TVM (Apache)**:
- **Relax**: graph IR with first-class dynamic shapes. **TensorIR**: loop-level IR with blocks that schedules transform.
- **MetaSchedule**: search over schedules with a learned cost model; good for unusual hardware where hand heuristics don't exist.
- Strong in edge and research settings; MLC-LLM is built on it.

## In my work
For a new NPU, the IREE model (HAL driver + codegen pipeline per target + ukernels) is the template most MLIR-based vendor stacks resemble, and AMD has used IREE with AIE back ends in public projects. XLA's sharding ideas apply when a model must split across multiple NPU columns or devices.

## Across the industry
| | IREE | XLA | TVM |
|---|---|---|---|
| IR base | MLIR throughout | HLO (C++), StableHLO in MLIR | Relax + TensorIR (own IR) |
| Scheduling | heuristics + ukernels | heuristics + autotuned matmuls | search (MetaSchedule) |
| Runtime | IREE runtime (HAL) | PJRT | TVM runtime / Relax VM |
| Main users | edge, custom accelerators | Google (TPU), JAX users | edge, research, MLC-LLM |

## Gotchas
- "XLA" may mean the TPU compiler, the GPU compiler or the OpenXLA project; say which.
- Search-based tuning gives great kernels but long compile times; cache results.
- Each moves fast: check current docs before claiming a component's status.

## Recall
- Q:: Input dialects for IREE? ;; A:: StableHLO, TOSA, torch (via torch-mlir).
- Q:: XLA's primary hardware? ;; A:: TPUs (and GPUs).
- Q:: TVM's loop-level IR? ;; A:: TensorIR.
- Q:: TVM's auto-scheduler? ;; A:: MetaSchedule.
- Q:: XLA's sharding approach? ;; A:: Shardy (MLIR-based, replacing GSPMD), driven by sharding annotations.

## You can now…
- [ ] Sketch each compiler's pipeline from graph to runtime
- [ ] Explain IREE dispatch regions and HAL
- [ ] Explain Shardy-style sharding propagation

## References
- IREE documentation (iree.dev)
- OpenXLA documentation and Shardy repository
- Apache TVM documentation: Relax, TensorIR, MetaSchedule
