---
title: "Boot process"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Boot process

> **Prereqs:** [OS basics](01-os-basics.md), [startup and linker scripts](../05-embedded-software/03-startup-and-linker-scripts.md), [memory protection and TrustZone](../04-embedded-architecture/05-memory-protection-and-trustzone.md) · **Home of:** boot chains · **Used by:** [device drivers](11-device-drivers.md), [embedded debugging](../09-debugging-profiling/06-embedded-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- PC boot: firmware (**UEFI**) initialises hardware → **bootloader** (GRUB) loads the kernel and initramfs → kernel initialises → **init** (systemd) starts services.
- Embedded boot: boot ROM → first-stage loader → **U-Boot** → Linux, or straight into an RTOS image.
- Versal boot (AMD UG1304/AM011): the platform management controller's ROM code unit runs the BootROM, which loads the **PLM** from the boot image (PDI); the PLM configures PL, NoC, DDR and AI Engine, then loads **TF-A**, **U-Boot** and Linux on the Arm cores. Zynq/ZynqMP use an **FSBL** instead of the PLM.
- **Device trees** describe embedded hardware to the kernel.
- Secure boot verifies signatures at each stage.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Steps of a Linux PC boot?* — UEFI firmware, bootloader, kernel with initramfs, init (systemd) and user space.
2. *What is a device tree?* — A data structure describing the hardware (addresses, interrupts, clocks) so one kernel binary can run on many boards.
3. *How does Versal's boot differ from ZynqMP's?* — Versal uses the PLM, run by the platform management controller, to load and configure everything; ZynqMP uses an FSBL on the Arm cores (per AMD UG1304) (details).

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Before any OS runs, a chain of small programs initialises memory, loads the next stage and (with secure boot) verifies it. When a board doesn't come up, knowing which stage owns what tells you where to look.

## Mental model
```
PC:      UEFI firmware ─▶ bootloader (GRUB / systemd-boot) ─▶ kernel + initramfs ─▶ init (systemd) ─▶ services
Arm SoC: Boot ROM ─▶ first-stage loader (SPL/FSBL) ─▶ TF-A (EL3) ─▶ U-Boot (EL2/EL1) ─▶ Linux (EL1) ─▶ init
Versal:  PMC BootROM (RCU) ─▶ PLM on PPU ─▶ PL, NoC, DDR, AIE config, PSM firmware ─▶ TF-A ─▶ U-Boot ─▶ Linux on A72s
```

## Core concepts
- **PC (UEFI)**: firmware runs POST, initialises DRAM and devices, reads the EFI system partition, runs the bootloader (or a unified kernel image); Secure Boot checks signatures (shim, signed kernels). ACPI tables describe hardware.
- **Kernel start**: decompress, set up memory management, initialise drivers, mount initramfs (early user space loads storage drivers, unlocks disks), pivot to the real root, start PID 1.
- **Embedded Linux (Arm)**: ROM code (in the SoC) loads a first-stage loader into SRAM (U-Boot SPL or vendor FSBL), which initialises DRAM and loads TF-A and U-Boot; U-Boot loads kernel, **device tree** (describes hardware: memory, peripherals, interrupts) and initramfs, then jumps to the kernel.
- **TF-A** (Trusted Firmware-A): EL3 secure monitor; provides PSCI (CPU on/off, suspend) and the secure/non-secure switch.
- **Versal** (AMD UG1304/AM011): the platform management controller's ROM code unit (RCU) runs the BootROM, which authenticates/decrypts and loads the **PLM** onto the PMC's platform processing unit (PPU). The PLM processes the boot image (PDI): CDOs (configuration data objects) to set up NoC, DDR, PL and the AI Engine array, loads PSM firmware (power management), then images for the R5Fs and A72s: TF-A (EL3), U-Boot, Linux. Zynq-7000/ZynqMP use an **FSBL** on the Arm cores instead.
- **MCU boot**: reset vector → startup code → `main` or RTOS; optional bootloader for firmware updates (A/B slots, MCUboot).
- **Secure boot**: root of trust in ROM + fused keys; each stage verifies the next's signature; measured boot records hashes (TPM).

## In my work
On VEK280 the PDI built by the Vitis/Vivado flow contains the PL bitstream, AIE configuration and software images; a design that configures the AIE array wrongly fails during PLM processing, visible on the PLM's UART log, long before Linux starts. On Ryzen AI, the NPU's firmware is loaded by the `amdxdna` driver after Linux boots.

## Across the industry
| Platform | Chain |
|---|---|
| x86 PC/server | UEFI → GRUB/systemd-boot → Linux |
| Raspberry Pi | GPU ROM → bootloader EEPROM → firmware → kernel |
| Phones (Android) | ROM → vendor bootloaders → TF-A/TEE → Android bootloader → kernel (verified boot) |
| AMD Versal | PMC ROM → PLM → TF-A → U-Boot → Linux |

## Gotchas
- A wrong device tree (memory size, interrupt numbers) boots a kernel that then fails in odd ways.
- Boot failures before the console is set up need JTAG or early UART output.
- Secure-boot fuses are one-time programmable: test with development keys.

## Recall
- Q:: What does the bootloader do? ;; A:: Loads the kernel (and initramfs, device tree) into memory and jumps to it.
- Q:: What is initramfs? ;; A:: An early root file system used to load drivers and mount the real root.
- Q:: Common embedded bootloader? ;; A:: U-Boot.
- Q:: What does secure boot do? ;; A:: Verifies each boot stage's signature before running it.
- Q:: What is TF-A? ;; A:: Trusted Firmware-A: secure-world firmware on Arm application processors.

## You can now…
- [ ] Walk through PC and embedded Arm boot chains stage by stage
- [ ] Describe the Versal boot sequence and what the PLM configures
- [ ] Explain device trees and secure boot chains of trust

## References
- AMD Versal System Software Developers Guide (UG1304) and TRM (AM011)
- Trusted Firmware-A documentation
- U-Boot documentation
- UEFI specification overview; Linux kernel documentation: boot protocol
