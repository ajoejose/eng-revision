---
title: "Memory protection and TrustZone"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory protection and TrustZone

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** MPU vs MMU, TrustZone-M (SAU, secure gateways) vs TrustZone-A (EL3 monitor)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- An **MPU** (memory protection unit) sets permissions on a few address regions without translation; an **MMU** translates and protects with page tables.
- MPUs catch stack overflows and isolate RTOS tasks on microcontrollers.
- **TrustZone** splits the system into secure and non-secure worlds.
- **TrustZone-A** (Cortex-A): a secure monitor at EL3 switches worlds; a trusted OS (e.g. OP-TEE) runs secure services.
- **TrustZone-M** (Armv8-M): the **SAU/IDAU** mark memory secure or not; non-secure code calls secure functions only through **secure gateway** entry points; no monitor mode.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *MPU vs MMU?* — MPU: permissions on a handful of regions, no address translation, cheap and deterministic. MMU: page-based translation and protection, needed for virtual memory and Linux.
2. *How does TrustZone-M differ from TrustZone-A?* — TrustZone-M switches state on function calls through secure gateways defined by the SAU, with no monitor; TrustZone-A uses an EL3 secure monitor and world switches.
3. *What is TrustZone used for?* — Protecting keys, secure boot, payments and DRM from a compromised normal-world OS.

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
- Q:: What does the SAU do? ;; A:: Defines which memory regions are secure, non-secure or non-secure-callable on Armv8-M.
- Q:: What is OP-TEE? ;; A:: An open-source trusted OS for TrustZone-A.
- Q:: How can an MPU catch stack overflow? ;; A:: Mark a guard region below the stack as no-access.
- Q:: Which exception level runs the secure monitor? ;; A:: EL3.
- Q:: Does an MPU translate addresses? ;; A:: No.

## You can now…
- [ ] TODO

## References
TODO
