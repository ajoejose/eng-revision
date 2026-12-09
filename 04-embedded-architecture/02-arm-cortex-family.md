---
title: "The Arm Cortex family"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The Arm Cortex family

> **Prereqs:** [MCU, MPU and SoC](01-mcu-mpu-soc.md), [ISA](../02-computer-architecture/01-isa.md) · **Home of:** Arm Cortex profiles · **Used by:** [interrupt controllers](04-interrupt-controllers.md), [memory protection and TrustZone](05-memory-protection-and-trustzone.md), [boot process](../03-os/13-boot-process.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Cortex-M**: microcontrollers, deterministic interrupts, no MMU (M0+, M4 with DSP and FPU, M7, M33, M55/M85 with Helium).
- **Cortex-R**: real-time and safety (automotive, storage); lockstep options; MPU.
- **Cortex-A**: application processors with MMU, running Linux or Android; also in Versal and Zynq.
- Privilege: Cortex-M has handler/thread modes and privileged/unprivileged levels; Cortex-A (AArch64) has **exception levels EL0–EL3** (user, kernel, hypervisor, secure monitor).
- Profiles share Arm concepts but differ in exception models and memory systems.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *M vs R vs A profiles?* — M: low-power microcontrollers. R: real-time and safety-critical. A: full application processors with MMU for rich OSes.
2. *What are AArch64 exception levels?* — EL0 user, EL1 kernel, EL2 hypervisor, EL3 secure monitor.
3. *Which Cortex cores are in Versal?* — Cortex-A72 (application) and Cortex-R5F (real-time), per AMD UG1304.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Arm cores are in nearly every embedded system, phone and many servers, including the control processors of AMD's adaptive SoCs. The three Cortex profiles differ in exception model, memory system and real-time behaviour, and the differences explain a lot of system design.

## Mental model
```
Cortex-M  microcontroller profile (Armv6-M/7-M/8-M)   no MMU, NVIC, deterministic, low power
Cortex-R  real-time profile (Armv7-R/8-R)             MPU, TCM, lockstep, fast interrupts
Cortex-A  application profile (Armv7-A/8-A/9-A)       MMU, caches, GIC, runs Linux/Android
```

## Core concepts
- **Cortex-M**: M0/M0+ (tiny), M3, M4 (DSP + optional FPU), M7 (dual-issue, caches, TCM), M23/M33 (Armv8-M with TrustZone-M), M55/M85/M52 (Armv8.1-M with Helium vector extension). Thumb-2 instructions; **NVIC**; modes: **thread** and **handler**; privilege: privileged/unprivileged; stacks MSP/PSP.
- **Cortex-R**: R4/R5/R52/R82; tightly coupled memories, MPU, error-correcting memories, **dual-core lockstep** (two cores run the same code, outputs compared) for ASIL-D/SIL-3 safety; used in automotive, storage controllers, modems, and as the RPU in Zynq UltraScale+ and Versal (Cortex-R5F).
- **Cortex-A**: A53/A55 (efficient), A72/A76/A78/X-series (performance), Neoverse for servers; MMU, multi-level caches, NEON, SVE on newer cores; big.LITTLE / DynamIQ clusters.
- **AArch64 exception levels**: EL0 (applications), EL1 (OS kernel), EL2 (hypervisor), EL3 (secure monitor, e.g. TF-A); plus Secure and Non-secure states (TrustZone). Exceptions go up in level; `eret` returns.
- **Interrupts**: NVIC (Cortex-M, vectored) vs GIC (Cortex-A/R, IRQ/FIQ, interrupt IDs); see [interrupt controllers](04-interrupt-controllers.md).

## In my work
Versal pairs dual Cortex-A72 (APU, Linux, XRT host code) with dual Cortex-R5F (RPU, real-time control, optionally lockstep), per AMD UG1304. Knowing which profile runs what explains the boot chain (TF-A at EL3, U-Boot and Linux), why real-time tasks go on the R5F, and where TrustZone boundaries lie.

## Across the industry
| Device | Cores |
|---|---|
| AMD Versal AI Edge | 2× A72 + 2× R5F |
| AMD Zynq UltraScale+ MPSoC | 4× A53 + 2× R5F |
| STM32H7 | Cortex-M7 (+ M4 on dual-core parts) |
| NXP S32K3 / S32Z automotive MCUs | Cortex-M7 / Cortex-R52 |
| Phones | Cortex-X/A7xx/A5xx clusters (DynamIQ) |

## Gotchas
- "Cortex-A" code can't run on Cortex-M: different instruction sets (A64 vs Thumb) and exception models.
- Lockstep halves usable cores for double reliability; check the mode a design uses.
- Helium (MVE) is Armv8.1-M only; Cortex-M4/M7 have the older DSP extension.

## Recall
- Q:: Which Cortex-M cores have Helium? ;; A:: Armv8.1-M cores such as M55, M85 and M52.
- Q:: What does lockstep mean on Cortex-R? ;; A:: Two cores run the same code and are compared to detect faults.
- Q:: Cortex-M handler vs thread mode? ;; A:: Handler mode runs exceptions; thread mode runs normal code.
- Q:: Which profile has an MMU? ;; A:: Cortex-A.
- Q:: Which EL does the Linux kernel run at? ;; A:: EL1.

## You can now…
- [ ] Compare Cortex-M, R and A on memory system, interrupts and use cases
- [ ] Explain AArch64 exception levels and what runs at each
- [ ] Name the Arm cores in Versal and Zynq UltraScale+ and their roles

## References
- Arm Cortex-M, Cortex-R and Cortex-A product pages and Technical Reference Manuals
- Arm Architecture Reference Manual (A-profile): exception model
- AMD Versal ACAP Technical Reference Manual (AM011) and UG1304
