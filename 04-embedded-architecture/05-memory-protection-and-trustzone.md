---
title: "Memory protection and TrustZone"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory protection and TrustZone

> **Prereqs:** [Arm Cortex family](02-arm-cortex-family.md), [virtual memory hardware](../02-computer-architecture/08-virtual-memory-hardware.md) · **Home of:** MPU and TrustZone · **Used by:** [boot process](../03-os/13-boot-process.md), [RTOS](../03-os/12-rtos.md)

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
Embedded systems need isolation too: a bug in one task shouldn't corrupt the kernel, and secrets (keys, DRM, payment) must be protected even if the main OS is compromised. MPUs give cheap isolation on MCUs; TrustZone creates a hardware-separated secure world.

## Mental model
```
MPU:   address → region check (base, size, permissions) → allow / MemManage fault      (no translation)
MMU:   VA → page tables → PA + permissions                                            (translation + protection)
TrustZone: every bus transaction carries a Secure / Non-secure bit; secure memory rejects non-secure access
```

## Core concepts
- **MPU** (Cortex-M/R): 8–16 regions with base, size, access permissions (privileged/unprivileged RW/RO/none), execute-never, memory attributes. Uses: stack guard regions, read-only code, isolating RTOS tasks (FreeRTOS-MPU, Zephyr userspace), marking DMA buffers non-cacheable.
- **TrustZone-A** (Armv8-A):
  - Two security states; **EL3 secure monitor** (e.g. Trusted Firmware-A) switches worlds via **SMC** calls.
  - Secure world runs a trusted OS (OP-TEE, vendor TEEs) with trusted applications; normal world runs Linux.
  - TZASC/TZPC hardware mark memory and peripherals secure.
- **TrustZone-M** (Armv8-M: Cortex-M23/M33/M55/M85):
  - No monitor mode; secure state change happens on function calls.
  - **SAU** (and implementation-defined IDAU) mark regions Secure, Non-secure, or Non-secure Callable (NSC).
  - Non-secure code calls secure services only through **SG** (secure gateway) instructions in NSC regions; secure code returns with `BXNS`.
  - Banked registers and stacks per state; secure faults on violations.
- **Use cases**: secure boot and key storage, firmware update verification (TF-M on Cortex-M), DRM, payment, attestation.

## In my work
Versal's boot runs TF-A at EL3 before U-Boot and Linux, so secure-world services and the PSCI interface (CPU power on/off) come from there; secure boot of PDIs is handled by the platform management controller. Understanding the EL3/EL2/EL1 split explains which component to debug when boot or power management fails.

## Across the industry
| Technology | Where |
|---|---|
| TrustZone-A + OP-TEE / vendor TEE | phones, SoCs, Versal/Zynq |
| TrustZone-M + TF-M | IoT MCUs (PSA Certified) |
| Intel SGX/TDX, AMD SEV-SNP | x86 confidential computing |
| Arm CCA (Realms) | Armv9 confidential computing |

## Gotchas
- MPU region size/alignment rules (power-of-two sizes on Armv7-M) waste memory.
- A non-secure DMA master can't reach secure memory: buffers must be placed correctly.
- Secure-world bugs are the worst kind: everything trusts it.

## Recall
- Q:: What does the SAU do? ;; A:: Defines which memory regions are secure, non-secure or non-secure-callable on Armv8-M.
- Q:: What is OP-TEE? ;; A:: An open-source trusted OS for TrustZone-A.
- Q:: How can an MPU catch stack overflow? ;; A:: Mark a guard region below the stack as no-access.
- Q:: Which exception level runs the secure monitor? ;; A:: EL3.
- Q:: Does an MPU translate addresses? ;; A:: No.

## You can now…
- [ ] Compare MPU and MMU and use an MPU stack guard
- [ ] Explain TrustZone-A world switching via EL3 and SMC
- [ ] Explain TrustZone-M SAU, NSC regions and secure gateways

## References
- Arm TrustZone for Armv8-M and Armv8-A documentation
- Trusted Firmware-A and Trusted Firmware-M documentation
- OP-TEE documentation
- Arm Cortex-M MPU application notes
