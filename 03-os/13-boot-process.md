---
title: "Boot process"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Boot process

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** UEFI → bootloader → kernel → init; embedded and Versal boot chains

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
- Q:: What does the bootloader do? ;; A:: Loads the kernel (and initramfs, device tree) into memory and jumps to it.
- Q:: What is initramfs? ;; A:: An early root file system used to load drivers and mount the real root.
- Q:: Common embedded bootloader? ;; A:: U-Boot.
- Q:: What does secure boot do? ;; A:: Verifies each boot stage's signature before running it.
- Q:: What is TF-A? ;; A:: Trusted Firmware-A: secure-world firmware on Arm application processors.

## You can now…
- [ ] TODO

## References
TODO
