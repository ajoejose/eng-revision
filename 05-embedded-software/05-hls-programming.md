---
title: "High-level synthesis"
tier: brief
crash: none
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# High-level synthesis

> **Prereqs:** [digital logic](../01-foundations/02-digital-logic.md), [FPGA and RISC-V](../04-embedded-architecture/09-fpga-and-riscv.md), [pipelining](../02-computer-architecture/02-pipelining.md) · **Home of:** high-level synthesis · **Used by:** [heterogeneous SoC](../04-embedded-architecture/08-heterogeneous-soc.md), [AIE programming](../12-parallel-programming/07-aie-programming.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **High-level synthesis (HLS)** compiles C/C++ into FPGA hardware: loops become pipelines, arrays become memories.
- `#pragma HLS PIPELINE II=1` aims to start a new loop iteration every cycle (**initiation interval**, II).
- `UNROLL` replicates loop bodies for parallelism; `ARRAY_PARTITION` splits arrays across memories so many elements can be read per cycle.
- `DATAFLOW` runs functions as concurrent stages connected by FIFOs.
- II is limited by memory ports, loop-carried dependences and resources; read the synthesis report.

**Must-know numbers and formulas**
- Latency ≈ (trip count − 1) × II + pipeline depth.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is the initiation interval?* — The number of cycles between starting successive loop iterations in a pipeline; II = 1 is full throughput.
2. *Why might II = 1 fail?* — Too few memory ports for the array accesses, or a loop-carried dependence (e.g. an accumulator with multi-cycle latency).
3. *What does DATAFLOW do?* — Turns sequential functions into concurrently running stages with FIFOs between them.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Writing RTL for every accelerator is slow. HLS turns C++ into hardware, letting software engineers build FPGA datapaths (data movers, pre-processing, custom operators) in days. On Versal, HLS kernels in the PL commonly feed AI Engine graphs.

## Mental model
Code describes hardware, not a sequence of instructions:
```
loop            → pipelined datapath (new iteration every II cycles)
unrolled loop   → replicated hardware (parallel)
array           → BRAM/URAM/registers (ports limit parallel access)
function        → hardware module; DATAFLOW → concurrent modules linked by FIFOs
```
Latency ≈ (trip count − 1) × II + pipeline depth.

## Core concepts
- **PIPELINE II=1**: start one iteration per cycle; II rises when resources or dependences don't allow it.
- **UNROLL factor=N**: N copies of the body; needs N× memory bandwidth.
- **ARRAY_PARTITION** (cyclic, block, complete) / **ARRAY_RESHAPE**: split an array over multiple memories (or registers) for more ports. A dual-port BRAM gives 2 accesses per cycle.
- **DATAFLOW**: task-level pipelining; producer/consumer functions run concurrently via `hls::stream` FIFOs or ping-pong buffers. Requires single-producer/single-consumer channels.
- **Interfaces**: `m_axi` (AXI4 master to DDR, bursts), `s_axilite` (control registers), `axis` (AXI4-Stream, e.g. to/from AIE).
- **II limiters**:
  - memory ports (two reads from one BRAM per cycle → partition),
  - loop-carried dependence (a floating-point accumulator with a 4–6 cycle adder latency → II = latency; fix with multiple partial sums),
  - resource limits (DSPs).
- **Types**: `ap_int<N>`, `ap_fixed<W, I>` arbitrary precision; narrower types use fewer LUTs/DSPs.
- **Reports**: achieved II, latency, resource use (LUT, FF, BRAM, DSP), timing estimate; C/RTL co-simulation verifies the hardware matches the C model.

## In my work
HLS and AIE share the vocabulary: II, pipelining, dataflow, double buffering, streams. A Versal design typically uses HLS kernels for DMA-like data movement and pre-processing in PL, connected by AXI4-Stream to AIE kernels that do vector math, all orchestrated from the Arm cores through XRT.

## Across the industry
| Tool | Vendor |
|---|---|
| Vitis HLS | AMD |
| Intel HLS Compiler / oneAPI FPGA | Intel |
| Catapult HLS, Stratus | Siemens, Cadence (ASIC flows) |
| Bambu, Dynamatic | academic/open source |

## Gotchas
- Code that's fast on a CPU (pointer chasing, dynamic allocation, recursion) doesn't synthesise or synthesises badly.
- `DATAFLOW` silently falls back to sequential if channels violate its rules; check the report.
- Achieved timing after place and route can be worse than the HLS estimate.

## Recall
- Q:: What does UNROLL do in HLS? ;; A:: Replicates loop body hardware to process several iterations at once.
- Q:: Why partition arrays? ;; A:: To get more memory ports so more elements can be accessed per cycle.
- Q:: What limits II from a reduction? ;; A:: The adder's latency creating a loop-carried dependence.
- Q:: Where do you check achieved II? ;; A:: The HLS synthesis report.
- Q:: How is HLS related to AIE work? ;; A:: Both use dataflow thinking; on Versal, PL kernels written in HLS often feed or post-process AI Engine graphs.

## You can now…
- [ ] Use PIPELINE, UNROLL, ARRAY_PARTITION and DATAFLOW to reach a target II
- [ ] Diagnose what limits II from a synthesis report
- [ ] Choose m_axi, s_axilite and axis interfaces for a kernel

## References
- AMD Vitis HLS User Guide (UG1399)
- Kastner, Matai and Neuendorffer, *Parallel Programming for FPGAs* (open book)
- AMD Vitis tutorials: HLS and AIE + PL designs
