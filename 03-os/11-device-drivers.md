---
title: "Device drivers"
tier: core
crash: 1w
roles: [runtime, kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Device drivers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** char devices, ioctl, mmap of device memory, IRQ top/bottom halves, kernel DMA API, PCIe BARs and MSI-X, XRT → amdxdna, the accel subsystem

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A driver is kernel code that makes a device usable: it registers with a subsystem and exposes an interface such as a **character device** (/dev/…) with `open`, `ioctl`, `mmap`.
- User space talks to accelerators mainly through **ioctl** (commands: create buffer, submit job) and **mmap** (map device or buffer memory).
- Interrupts are handled in two halves: a fast **top half** (acknowledge) and a deferred **bottom half** (workqueue, threaded IRQ).
- The kernel **DMA API** maps buffers for devices: **coherent** allocations (always consistent) vs **streaming** mappings (map/unmap around each transfer, with cache maintenance).
- PCIe devices expose registers through **BARs** and signal with **MSI-X** interrupts. AMD's NPU uses the **amdxdna** driver in the Linux **accel** subsystem, with XRT as the user-space runtime.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a user-space runtime submit work to an NPU?* — Allocate buffer objects (ioctl), mmap them to fill data, build a command referencing them, submit it via ioctl, then wait on a fence or interrupt for completion.
2. *Coherent vs streaming DMA mappings?* — Coherent memory is always visible to both CPU and device (may be uncached). Streaming maps a normal buffer for one transfer direction, with cache sync at map/unmap.
3. *Why split interrupt handling into halves?* — The top half runs with interrupts limited and must be short; heavy work moves to a bottom half that can sleep and be scheduled.

</details>
<!-- p0:end -->

---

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
- Q:: What is a BAR? ;; A:: A PCIe base address register: a window of device memory or registers mapped into the host address space.
- Q:: What is MSI-X? ;; A:: Message-signalled interrupts: the device writes to a special address to raise one of many interrupt vectors.
- Q:: Which kernel subsystem hosts NPU drivers like amdxdna? ;; A:: The DRM-based accel subsystem (drivers/accel).
- Q:: What does ioctl provide? ;; A:: A device-specific command channel from user space to the driver.
- Q:: Why must DMA buffers be pinned? ;; A:: So their physical pages can't move or be swapped during the transfer.

## You can now…
- [ ] TODO

## References
TODO
