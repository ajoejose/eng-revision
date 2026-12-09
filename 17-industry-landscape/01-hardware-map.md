---
title: "Hardware map"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: 2026-12   # for industry facts
---

# Hardware map

> **Prereqs:** [why accelerators](../11-accelerators/01-why-accelerators.md) · **Home of:** the hardware map · **Used by:** [software stacks](02-software-stacks.md), [trends](03-trends.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Datacenter GPUs: **NVIDIA** (Hopper H100/H200, Blackwell B200/GB200), **AMD Instinct** (MI300X, MI325X, MI350 series).
- Custom accelerators: **Google TPU**, **AWS Trainium/Inferentia**, Microsoft Maia, Meta MTIA.
- Startups: **Cerebras** (wafer-scale), **Groq** (deterministic LPU), **Tenstorrent** (RISC-V + Tensix cores), SambaNova, and others.
- Client and edge NPUs: **AMD XDNA** (Ryzen AI), **Intel NPU** (Core Ultra), **Qualcomm Hexagon**, **Apple Neural Engine**.
- Status changes fast: check dates before quoting any of this (Last verified: Dec 2026).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Name three custom datacenter AI chips besides GPUs.* — Google TPU, AWS Trainium, Meta MTIA (also Microsoft Maia).
2. *Which client NPUs compete with XDNA?* — Intel's NPU in Core Ultra, Qualcomm's Hexagon NPU in Snapdragon X, Apple's Neural Engine.
3. *What's distinctive about Cerebras and Groq?* — Cerebras uses a wafer-scale chip with huge on-chip memory; Groq uses a deterministic, compiler-scheduled architecture with on-chip SRAM.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Interviewers at any AI hardware company expect you to place their chip among competitors: who targets training vs inference, datacenter vs client, and what each architecture bets on. Knowing the map also tells you where the jobs are.

## Mental model
Two axes: **where it runs** (datacenter, client PC, phone, embedded) and **what it bets on** (programmable SIMT, systolic matrix units, spatial dataflow, or huge on-chip SRAM).

```
                 programmable SIMT        matrix/systolic         spatial / SRAM-heavy
datacenter       NVIDIA, AMD Instinct     TPU, Trainium, MTIA     Cerebras, Groq, Tenstorrent
client PC        iGPUs                    Intel NPU               AMD XDNA (AIE array)
phone / edge     mobile GPUs              Apple ANE, Hexagon      Versal AIE (embedded)
```

## Core concepts
**Datacenter (figures from vendor datasheets, Dec 2026, dense):**
| Chip | BF16 TFLOP/s | Memory | Bandwidth | Bet |
|---|---|---|---|---|
| NVIDIA H100 SXM | 989 | 80 GB HBM3 | 3.35 TB/s | SIMT + Tensor Cores, CUDA ecosystem |
| NVIDIA B200 | 2,250 | 180 GB usable HBM3e | 8 TB/s | FP4, NVLink 5 scale-up |
| AMD MI300X | 1,307 | 192 GB HBM3 | 5.3 TB/s | memory capacity, ROCm |
| Google TPU v5p / v6e | 459 / 918 | 95 / 32 GB | 2.77 / 1.6 TB/s | systolic MXUs, ICI torus, XLA |
| Cerebras WSE-3 | 125 PFLOP/s FP16 (wafer) | 44 GB on-chip SRAM | 21 PB/s on-chip | whole wafer, 900,000 cores |

Others: AWS Trainium and Inferentia, Microsoft Maia, Meta MTIA (all custom ASICs for their own clouds); Groq (compiler-scheduled LPU with on-chip SRAM); Tenstorrent (Tensix cores with RISC-V control, 1.5 MB SRAM per core on Wormhole); SambaNova (reconfigurable dataflow).

**Client NPUs** (Copilot+ PCs need 40+ TOPS):
- **AMD XDNA2** (Ryzen AI 300): AIE-ML array, up to 50 TOPS.
- **Intel NPU 4** (Lunar Lake): 6 neural compute engines, 2,048 int8 MACs/cycle, 12 SHAVE DSPs, up to 48 TOPS.
- **Qualcomm Hexagon** (Snapdragon X): scalar, vector and tensor units.
- **Apple Neural Engine**: in every M- and A-series chip, reached through Core ML.

## In my work
XDNA sits in the client-NPU row but its architecture (a spatial AIE array with explicit DMA) is closer to Cerebras and Tenstorrent than to Intel's or Apple's NPUs. That makes AIE experience transferable to spatial-dataflow startups, and the compiler skills (MLIR, tiling, scheduling) transfer to all of them.

## Across the industry
The real competition is software: CUDA's lead comes from libraries (cuBLAS, cuDNN, CUTLASS, NCCL) and framework integration, not peak FLOPs. Every other vendor's hiring is heavy on compiler and kernel engineers for this reason. See [software stacks](02-software-stacks.md).

## Gotchas
- Quote dense figures; sparse figures are 2× and vendors mix them in marketing.
- TOPS for NPUs are int8 (sometimes int4) peaks; real LLM speed is bandwidth-bound.
- Chip names and generations change yearly: re-check before an interview.

## Recall
- Q:: NVIDIA's generation after Hopper? ;; A:: Blackwell.
- Q:: AMD's datacenter GPU line? ;; A:: Instinct (MI300 series and later).
- Q:: Tenstorrent's core design? ;; A:: Tensix cores with RISC-V control.
- Q:: Apple's NPU name? ;; A:: Neural Engine.
- Q:: Qualcomm's NPU? ;; A:: Hexagon.

## You can now…
- [ ] Place any AI chip on the where-it-runs × architecture-bet map
- [ ] Quote H100, B200, MI300X and TPU figures and explain the ridge point they imply
- [ ] Explain why software ecosystems decide competitiveness

## References
- NVIDIA H100 and B200 datasheets
- AMD Instinct MI300X datasheet
- Google Cloud TPU documentation (v5e, v5p, v6e)
- Intel Lunar Lake NPU 4 briefing (Hot Chips 2024)
- Cerebras WSE-3 announcement (2024)
