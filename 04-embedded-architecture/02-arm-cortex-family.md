---
title: "The Arm Cortex family"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The Arm Cortex family

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Cortex-M vs R vs A, privilege levels, exception levels, use cases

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
- Q:: Which Cortex-M cores have Helium? ;; A:: Armv8.1-M cores such as M55, M85 and M52.
- Q:: What does lockstep mean on Cortex-R? ;; A:: Two cores run the same code and are compared to detect faults.
- Q:: Cortex-M handler vs thread mode? ;; A:: Handler mode runs exceptions; thread mode runs normal code.
- Q:: Which profile has an MMU? ;; A:: Cortex-A.
- Q:: Which EL does the Linux kernel run at? ;; A:: EL1.

## You can now…
- [ ] TODO

## References
TODO
