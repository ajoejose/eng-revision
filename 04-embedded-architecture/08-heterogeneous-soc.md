---
title: "Heterogeneous SoCs"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Heterogeneous SoCs

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Zynq, Zynq UltraScale+, Versal (PS + PL + AIE + NoC), phone SoCs (CPU + GPU + NPU + DSP)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Heterogeneous SoCs** combine different processors so each task runs where it's most efficient.
- Zynq: Arm CPUs (**PS**) + FPGA fabric (**PL**). Zynq UltraScale+: adds real-time cores and a GPU.
- **Versal**: Arm application and real-time cores, PL, **AI Engine array**, DSP blocks, and a hardened **NoC** connecting them to DDR.
- Phone and laptop SoCs: CPU clusters + GPU + **NPU** + DSP + ISP sharing memory under one power budget.
- The hard parts are partitioning work, moving data between units, and synchronisation, not raw compute.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How would you split an ML pipeline on Versal?* — Pre/post-processing and control on the Arm cores, custom data movement or I/O in PL, dense tensor compute on the AI Engine array, all connected through the NoC and DDR.
2. *Why do SoCs include an NPU if there's a GPU?* — For sustained inference the NPU gives much better performance per watt, which matters on battery.
3. *What's the main cost in heterogeneous systems?* — Data movement and synchronisation between units, which can erase the compute gains.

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
- Q:: What are PS and PL? ;; A:: Processing system (hard Arm cores) and programmable logic (FPGA fabric).
- Q:: What does Versal's NoC do? ;; A:: Hardened network connecting PS, PL, AI Engines and memory controllers.
- Q:: Name four engines in a phone SoC. ;; A:: CPU, GPU, NPU, DSP (also ISP).
- Q:: Which AMD devices have AI Engines? ;; A:: Versal AI Core/Edge series and Ryzen AI (XDNA).
- Q:: What limits a phone SoC's total performance? ;; A:: The power and thermal budget.

## You can now…
- [ ] TODO

## References
TODO
