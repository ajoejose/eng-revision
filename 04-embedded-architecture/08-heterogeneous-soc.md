---
title: "Heterogeneous SoCs"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Heterogeneous SoCs

> **Prereqs:** [MCU, MPU and SoC](01-mcu-mpu-soc.md), [caches, DMA and coherence](06-caches-dma-coherence.md) · **Home of:** heterogeneous SoCs · **Used by:** [XDNA NPU](../11-accelerators/05-xdna-npu.md), [FPGA and RISC-V](09-fpga-and-riscv.md)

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
No single processor is efficient at everything. Phones, laptops and adaptive SoCs put CPUs, GPUs, NPUs, DSPs and FPGA fabric on one die (or package) so each task runs where it costs the least energy, all within one power budget.

## Mental model
```
            ┌──────── shared DRAM (LPDDR) ────────┐
            │       interconnect / NoC             │
  CPU cluster   GPU    NPU    DSP    ISP   (FPGA PL)   peripherals
  control,      graphics, dense ML, signal, camera,  custom
  OS, serial    parallel  inference  audio  pipeline datapaths
```
The engines are fast; moving data between them and synchronising is the hard part.

## Core concepts
- **Zynq-7000**: dual Cortex-A9 (PS) + FPGA fabric (PL), AXI ports between them.
- **Zynq UltraScale+ MPSoC**: quad Cortex-A53, dual Cortex-R5F, Mali GPU (EG/EV), PL, video codec (EV).
- **Versal AI Core / AI Edge**: dual Cortex-A72 (APU), dual Cortex-R5F (RPU), platform management controller (PMC), PL, DSP engines, **AI Engine array** (AIE or AIE-ML), and a hardened **NoC** linking everything to DDR/LPDDR controllers.
- **Ryzen AI (XDNA)**: Zen CPU cores + RDNA GPU + XDNA NPU (AIE-ML array) sharing LPDDR5X in one SoC.
- **Phone SoCs** (Snapdragon, Apple A-series, Dimensity): big.LITTLE CPU clusters, GPU, NPU (Hexagon, Neural Engine), DSPs, ISP, modem.
- **Shared memory issues**: coherence (I/O-coherent ports vs explicit cache flush/invalidate), IOMMU/SMMU address translation, bandwidth contention between engines.
- **Partitioning**: put each stage where it's efficient (pre-processing on CPU/DSP, matmuls on NPU, post-processing on CPU), but count the cost of handoffs; sometimes a "slower" engine wins because it avoids a copy.
- **Power management**: per-engine power domains and DVFS; the NPU exists largely because it does inference at a fraction of the GPU's power.

## In my work
Versal VEK280 work involves exactly this partitioning: PL for data movers and custom pre-processing, AIE-ML array for the ML compute, Arm cores running Linux and XRT to orchestrate, connected through the NoC. On Ryzen AI the NPU is fixed-function from the system's point of view, but the same questions (who owns the buffer, is it coherent, who waits on whom) arise between CPU, iGPU and NPU.

## Across the industry
| SoC | Engines | ML engine |
|---|---|---|
| AMD Versal AI Edge (VEK280) | A72, R5F, PL, AIE-ML | AIE-ML array |
| AMD Ryzen AI 300 | Zen 5, RDNA 3.5, XDNA2 | XDNA2 (50 TOPS) |
| Apple M-series | P/E cores, GPU, Neural Engine | ANE |
| Qualcomm Snapdragon X | Oryon CPU, Adreno GPU, Hexagon NPU | Hexagon |
| NVIDIA Jetson Orin | Arm cores, Ampere GPU, DLA | GPU + DLA |

## Gotchas
- Forgetting cache maintenance on non-coherent buffers gives stale data that appears only sometimes.
- Peak TOPS per engine don't add up: they share memory bandwidth and the power budget.
- Each engine has its own toolchain; integration testing across them is where schedules slip.

## Recall
- Q:: What are PS and PL? ;; A:: Processing system (hard Arm cores) and programmable logic (FPGA fabric).
- Q:: What does Versal's NoC do? ;; A:: Hardened network connecting PS, PL, AI Engines and memory controllers.
- Q:: Name four engines in a phone SoC. ;; A:: CPU, GPU, NPU, DSP (also ISP).
- Q:: Which AMD devices have AI Engines? ;; A:: Versal AI Core/Edge series and Ryzen AI (XDNA).
- Q:: What limits a phone SoC's total performance? ;; A:: The power and thermal budget.

## You can now…
- [ ] Describe Zynq, Zynq UltraScale+ and Versal block diagrams
- [ ] Partition a pipeline across CPU, NPU, DSP and PL with handoff costs
- [ ] Explain coherence and IOMMU issues for shared buffers

## References
- AMD Versal Technical Reference Manual (AM011)
- AMD Zynq UltraScale+ MPSoC TRM (UG1085)
- AMD VEK280 evaluation board user guide
- Qualcomm and Apple public SoC overviews
