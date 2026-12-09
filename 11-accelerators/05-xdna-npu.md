---
title: "The XDNA NPU"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The XDNA NPU

> **Prereqs:** [AIE architecture](04-aie-architecture.md), [device drivers](../03-os/11-device-drivers.md), [heterogeneous SoCs](../04-embedded-architecture/08-heterogeneous-soc.md) · **Home of:** the XDNA client NPU · **Used by:** [where XDNA fits](../17-industry-landscape/03-trends.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **XDNA** is AMD's client NPU (Ryzen AI), built from an **AI Engine array** (AIE-ML generation) inside the laptop SoC; **XDNA2** is the larger, faster follow-on (marketed at up to 50 TOPS for Ryzen AI 300, vs 10–16 TOPS for first-generation XDNA).
- It shares system memory with CPU and GPU; data reaches the array through shim DMAs, memory tiles and compute tiles.
- The array can be **partitioned spatially** (column groups for different workloads) and **time-multiplexed** between contexts.
- Software stack (public): Linux **amdxdna** driver, **XRT** runtime, the open **mlir-aie / IRON** toolchain, and, for models, **Ryzen AI Software**: ONNX Runtime with the **Vitis AI Execution Provider** (which partitions the graph between NPU and CPU), the **AMD Quark** quantiser, and ONNX Runtime GenAI (OGA) for LLMs.
- Its strength is sustained, efficient inference (vision, speech, small LLMs) on battery; bandwidth to shared LPDDR limits large models.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does XDNA differ from a discrete GPU?* — It's a spatial dataflow array of VLIW tiles on the laptop SoC sharing LPDDR, optimised for performance per watt, with compile-time mapping instead of runtime warp scheduling.
2. *What limits LLM decode speed on a laptop NPU?* — Shared memory bandwidth: every token streams the weights from LPDDR, so tokens/s ≈ bandwidth ÷ weight bytes.
3. *What is spatial partitioning on XDNA?* — Assigning groups of array columns to different workloads or contexts so they run concurrently.

</details>
<!-- p0:end -->

---

## Why it exists

Laptops now run AI workloads locally (camera effects, transcription, assistants, small LLMs). Running them continuously on the CPU or GPU drains the battery. A dedicated NPU does the same inference at a fraction of the power. XDNA is AMD's client NPU, built from the AI Engine array, and the hardware you know best; this page connects it to the system around it and to competing NPUs.

## Mental model

A specialist workshop built into an office building. It shares the building's loading dock (system memory) with everyone else, gets its jobs through a front desk (driver and runtime), and does a narrow set of tasks extremely efficiently. Its speed for big jobs is set less by how fast its workers are and more by how fast the shared loading dock can deliver materials.

```
 Laptop SoC
 ┌────────────┬──────────┬───────────────────────────┐
 │ CPU cores  │   GPU    │   XDNA NPU (AIE-ML array) │
 └─────┬──────┴────┬─────┴──────────────┬────────────┘
       └───────────┴── memory controller ┴── LPDDR5X (shared)
 Software: app → ONNX Runtime / framework → XRT runtime → amdxdna driver → NPU
```

**Where the analogy breaks:** the NPU can be split between several jobs at once (spatial partitioning) and switched between contexts, more like a shared lab than a single workshop.

## Core concepts

### 1. Hardware
XDNA is an AIE-ML array (compute tiles, memory tiles, shim tiles) integrated into Ryzen AI SoCs; XDNA2 is the larger second generation, marketed at up to 50 TOPS on Ryzen AI 300 parts, and able to run up to eight concurrent models (AMD). It uses the shared system LPDDR, with on-array SRAM (tile and memory-tile memory) as the working storage.

### 2. Partitioning and multitasking
The array can be divided into column groups so several models or contexts run concurrently, and contexts can be time-multiplexed. That's how background effects and an application model can share the NPU.

### 3. Software stack (public)
- **amdxdna** Linux driver (in the kernel's accel subsystem), plus the Windows driver.
- **XRT** user-space runtime: buffer objects, kernels, command submission.
- **mlir-aie / IRON** and **Peano** for open, low-level programming.
- Model deployment through ONNX Runtime with AMD's execution provider and quantisation tools (Ryzen AI Software: export to ONNX → quantise with AMD Quark → run with the Vitis AI EP; LLMs through OGA).

### 4. Performance limits
Compute (TOPS) matters for compute-bound layers (convolutions, prefill), but LLM decode is bandwidth-bound: tokens/s ≈ shared memory bandwidth ÷ weight bytes per token. Quantisation (int8, int4) and keeping data on-array as long as possible are the main levers.

### Running example
A 7B-parameter model with int4 weights (≈3.5 GB) on a Ryzen AI 300 laptop with ≈120 GB/s peak bandwidth (LPDDR5X-7500, 128-bit): about 29 ms per token at best, ≈34 tokens/s, regardless of TOPS. A vision model with heavy convolutions, by contrast, can be compute-bound and benefit directly from more TOPS.

### 🔬 P2: System-level details
Command submission and synchronisation (fences), power management and clock gating per column, preemption and context switching cost, IOMMU and memory isolation between processes, and how the OS schedules NPU work alongside GPU work.

## In my work

Public-source prompts:
- Describe the life of one inference request from the application through ONNX Runtime, XRT and the driver to the array and back.
- What limits utilisation when a model has many small layers, and how do compilers address it (fusion, keeping intermediates on-array)?
- How would you explain XDNA's advantage and limits to a hiring manager from a GPU company?

## Across the industry

| | AMD XDNA / XDNA2 | Intel NPU (Core Ultra) | Qualcomm Hexagon NPU | Apple Neural Engine |
|---|---|---|---|---|
| Architecture | spatial AIE-ML array | neural compute engines (MAC arrays) + SHAVE DSPs | scalar/vector/tensor units | proprietary |
| Programming | ONNX Runtime EP, XRT, mlir-aie | OpenVINO | QNN / AI Engine Direct | Core ML |
| Memory | shared LPDDR | shared LPDDR | shared LPDDR | unified memory |
| Openness | open low-level toolchain (mlir-aie) | partly open | closed | closed |

## Gotchas

- **Quoting TOPS for LLM decode speed:** bandwidth decides it.
- **Ignoring host overhead:** small models can be dominated by submission and synchronisation costs.
- **Mixing marketing TOPS (int8, sometimes sparse) with dense or FP numbers.**

## Recall
- Q:: Which AIE generation does XDNA use? ;; A:: AIE-ML (AIE2); XDNA2 is an enhanced, larger array.
- Q:: Linux driver for XDNA? ;; A:: amdxdna.
- Q:: Runtime used by the host? ;; A:: XRT.
- Q:: Open-source programming toolchain? ;; A:: mlir-aie with IRON.
- Q:: Memory the NPU uses for weights? ;; A:: Shared system memory (LPDDR), staged through on-chip memory tiles.

## You can now…
- [ ] Explain where XDNA sits in a laptop SoC and what it shares.
- [ ] Describe the public software stack from application to array.
- [ ] Estimate LLM decode speed on an NPU from bandwidth and model size.
- [ ] Compare XDNA with Intel, Qualcomm and Apple NPUs.

## References
- AMD Ryzen AI Software documentation.
- Linux kernel documentation: drivers/accel/amdxdna.
- github.com/Xilinx/mlir-aie and github.com/amd/xdna-driver.
