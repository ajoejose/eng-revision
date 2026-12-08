---
title: "FPGA fabric and embedded RISC-V"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# FPGA fabric and embedded RISC-V

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** LUTs, BRAM/URAM, DSP slices, routing; RISC-V embedded profiles and custom extensions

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
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: What does a LUT implement? ;; A:: Any small Boolean function of its inputs.
- Q:: BRAM vs URAM? ;; A:: Block RAM is smaller and more flexible; UltraRAM is larger, denser on-chip memory (Xilinx).
- Q:: RISC-V M extension? ;; A:: Integer multiply and divide.
- Q:: What does RV32E change? ;; A:: Reduces the register count to 16 for smaller cores.
- Q:: Why do FPGAs clock slower than ASICs? ;; A:: Programmable routing and LUTs add delay.

## You can now…
- [ ] TODO

## References
TODO
