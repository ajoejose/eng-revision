---
title: "FPGA fabric and embedded RISC-V"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# FPGA fabric and embedded RISC-V

> **Prereqs:** [digital logic](../01-foundations/02-digital-logic.md), [ISA](../02-computer-architecture/01-isa.md) · **Home of:** FPGA fabric and embedded RISC-V · **Used by:** [HLS programming](../05-embedded-software/05-hls-programming.md), [heterogeneous SoC](08-heterogeneous-soc.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- FPGA fabric: **LUTs** implement logic, flip-flops store state, **BRAM/URAM** give on-chip memory, **DSP slices** do multiply-accumulate, and programmable routing connects them.
- FPGAs give custom datapaths and deterministic latency at lower clock rates than ASICs.
- **RISC-V** embedded cores use the base ISA (RV32I/E) plus extensions: M (multiply), C/Zc* (compressed code), F (float), and custom instructions.
- Accelerators often embed small RISC-V cores for control and scheduling.
- The ratified RVA/RVB profiles target application-class cores; embedded designs pick extensions directly.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When choose an FPGA over a GPU?* — When you need custom datapaths, very low or deterministic latency, unusual data types or I/O, and can accept harder development.
2. *What is a DSP slice?* — A hardened multiplier-accumulator block in the FPGA fabric, used for arithmetic-heavy logic.
3. *Why do accelerators embed RISC-V cores?* — Open, small and extensible cores for control, scheduling and custom instructions without licensing.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
FPGAs let you build a custom datapath without taping out a chip: the reason AMD (Xilinx) adaptive SoCs exist. RISC-V gives anyone a free, extensible ISA, which is why so many accelerators use small RISC-V cores for control. Both appear around AI hardware constantly.

## Mental model
```
FPGA fabric: sea of configurable blocks + programmable routing
  CLB (LUTs + flip-flops + carry)   BRAM / URAM (memories)   DSP slices (MACs)   I/O, transceivers
  bitstream configures what each LUT computes and how wires connect
```

## Core concepts
- **LUT**: a small memory (6-input on modern AMD parts) holding a truth table, so it implements any 6-input Boolean function; plus flip-flops and carry chains for adders.
- **BRAM** (36 Kb blocks, dual-port) and **URAM** (288 Kb, denser, on UltraScale+/Versal): on-chip memories for buffers and FIFOs; partitioning arrays across many BRAMs gives bandwidth.
- **DSP slices** (DSP48E2 on UltraScale+, DSP58 on Versal): hardened multiply-accumulate (e.g. 27×18 multiplier + 48-bit accumulator; DSP58 adds floating-point and vector int8 modes). The FPGA's MAC budget = number of DSPs.
- **Routing** dominates delay: FPGAs typically close timing at a few hundred MHz vs GHz for ASICs. Utilisation above ~80% makes timing closure hard.
- **Flow**: RTL/HLS → synthesis → place and route → timing analysis → bitstream; partial reconfiguration swaps regions at run time.
- **RISC-V for embedded**: RV32I base (RV32E = 16 registers), extensions M (mul/div), A (atomics), F/D (float), C/Zc* (compressed), V (vectors), Zb* (bit manipulation); custom opcode space for accelerator instructions. Soft cores (MicroBlaze V on AMD FPGAs is RISC-V based; VexRiscv, PicoRV32) run on FPGA fabric.
- **Profiles**: RVA23 etc. for application processors; embedded designs choose extensions directly.

## In my work
Versal combines all three: PL (FPGA fabric with DSP58s) for custom data movers and pre-processing, AIE arrays for vector/ML math, and Arm cores for control. HLS kernels in PL often feed AIE graphs over AXI-Stream, so FPGA resource and timing reports are part of system-level performance work.

## Across the industry
| Product | Use |
|---|---|
| AMD Versal / UltraScale+ | adaptive SoCs, networking, ADAS, prototyping |
| Intel Agilex | FPGA with hard processors |
| SiFive, Andes cores | licensable RISC-V CPUs |
| Tenstorrent, Esperanto, many NPUs | RISC-V control/compute cores |

## Gotchas
- Utilisation numbers hide routing congestion; timing can fail at 60% LUT use.
- DSP-heavy designs run out of DSPs before LUTs; plan MAC budgets first.
- "RISC-V compatible" says little without the exact extension string (e.g. RV32IMAC_Zicsr).

## Recall
- Q:: What does a LUT implement? ;; A:: Any small Boolean function of its inputs.
- Q:: BRAM vs URAM? ;; A:: Block RAM is smaller and more flexible; UltraRAM is larger, denser on-chip memory (Xilinx).
- Q:: RISC-V M extension? ;; A:: Integer multiply and divide.
- Q:: What does RV32E change? ;; A:: Reduces the register count to 16 for smaller cores.
- Q:: Why do FPGAs clock slower than ASICs? ;; A:: Programmable routing and LUTs add delay.

## You can now…
- [ ] Describe LUTs, BRAM/URAM, DSP slices and routing
- [ ] Estimate an FPGA's MAC throughput from DSP count and clock
- [ ] Read a RISC-V ISA string and pick extensions for an embedded core

## References
- AMD UltraScale Architecture CLB, Memory Resources and DSP48E2 user guides (UG574, UG573, UG579)
- AMD Versal DSP Engine architecture manual (AM004)
- RISC-V ISA specifications and profiles (riscv.org)
