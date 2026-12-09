---
title: "Device drivers"
tier: core
crash: 1w
roles: [runtime, kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Device drivers

> **Prereqs:** [I/O, interrupts and DMA](../02-computer-architecture/11-io-interrupts-dma.md), [virtual memory](07-virtual-memory.md), [atomics and synchronisation](04-atomics-and-synchronization.md) · **Home of:** device drivers and the accelerator software stack · **Used by:** [XDNA NPU](../11-accelerators/05-xdna-npu.md), [NPU hang runbook](../16-production-engineering/08-runbook-npu-hang.md)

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

Every accelerator is reached through a kernel driver: it discovers the device, manages its memory and contexts, submits work, handles interrupts and enforces isolation between processes. User-space runtimes (CUDA, ROCm, XRT) are thin layers over driver interfaces. Runtime, driver and system roles at AI-chip companies test this directly, and it explains many performance and hang issues seen from the compiler side.

## Mental model

An embassy between two countries. User programs can't enter the device's territory directly; they file requests with the embassy (system calls to the driver), which checks them, translates them into the device's language (register writes, DMA descriptors), and reports back when work is done (interrupts, fences).

```
 application
   │  runtime API (XRT / CUDA / HIP)
 user-space runtime ── ioctl: create BO, map, submit command, wait ──┐
   │  mmap: CPU access to buffers                                     │
 ──────────────────────────── kernel ─────────────────────────────────┤
 driver (amdxdna / nvidia / amdgpu): memory mgmt, contexts, scheduler, IRQs
   │  PCIe / on-chip bus: MMIO (BARs), DMA, MSI-X interrupts
 device firmware + hardware
```

**Where the analogy breaks:** for performance, some paths bypass the embassy entirely: user-space can write directly to mapped command buffers and doorbells, with the driver only setting things up.

## Core concepts

### 1. Driver models
Character devices with `open`, `read/write`, `ioctl`, `mmap`; GPU/NPU drivers usually use the **DRM** framework (or the newer **accel** subsystem for compute accelerators) with render nodes, GEM buffer objects and scheduler helpers.

### 2. Memory management
Buffer objects (BOs) represent memory usable by the device: allocate, map to user space (`mmap`), pin, map for DMA (kernel DMA API with IOMMU), and share between devices or processes (**dma-buf**).

### 3. Command submission
User space fills a command buffer referencing BOs and submits it via ioctl (or rings a doorbell in a user-mapped queue). The driver (or firmware) schedules it onto hardware queues or contexts, possibly time-slicing or partitioning between processes.

### 4. Completion and synchronisation
Devices signal completion by interrupts (MSI-X) or memory writes; the driver signals **fences** that user space waits on (or polls). Fences let work chain across devices without CPU round trips.

### 5. Interrupt handling
Top half acknowledges quickly; bottom half (threaded IRQ, workqueue) processes completions, wakes waiters and recycles resources.

### 6. PCIe basics
The device exposes registers and memory windows via **BARs**, interrupts via **MSI-X**, and DMA through the IOMMU. Integrated NPUs (like XDNA) sit on the SoC fabric but are typically presented to the OS as PCIe-like devices.

### Running example: one NPU inference call (public view)
Runtime creates BOs for weights, inputs and outputs (ioctl), maps and fills them (mmap), builds a command that loads the configured design and references the BOs, submits it to a hardware context (ioctl), and waits on the completion fence; the driver's interrupt handler marks the fence signalled when the firmware reports completion.

### 🔬 P2: Deeper driver topics
DRM GPU scheduler and job timeouts/recovery, preemption and context switching, power management (runtime PM), dma-buf fences across devices, SVA with PASID, and firmware interfaces (mailboxes).

## In my work

Prompts:
- Using the public amdxdna driver and XRT, describe how a hardware context, a BO and a command relate.
- What evidence (dmesg, fence timeouts, firmware logs) distinguishes a driver problem from a design-level hang?

## Across the industry

| Stack | Kernel driver | User runtime |
|---|---|---|
| NVIDIA | nvidia (open kernel modules) | CUDA driver API / runtime |
| AMD GPU | amdgpu (DRM) | ROCm (HIP, ROCr) |
| AMD NPU | amdxdna (accel) | XRT |
| Intel NPU | ivpu (accel) | Level Zero / OpenVINO |
| Habana / others | accel drivers | vendor runtimes |

## Gotchas

- **Treating submission as synchronous** (submit returns before work finishes).
- **Leaking BOs or mappings** across contexts.
- **Ignoring timeouts and recovery** paths in runtime code.

## Recall
- Q:: What is a BAR? ;; A:: A PCIe base address register: a window of device memory or registers mapped into the host address space.
- Q:: What is MSI-X? ;; A:: Message-signalled interrupts: the device writes to a special address to raise one of many interrupt vectors.
- Q:: Which kernel subsystem hosts NPU drivers like amdxdna? ;; A:: The DRM-based accel subsystem (drivers/accel).
- Q:: What does ioctl provide? ;; A:: A device-specific command channel from user space to the driver.
- Q:: Why must DMA buffers be pinned? ;; A:: So their physical pages can't move or be swapped during the transfer.

## You can now…
- [ ] Describe the layers from application to device and what each does.
- [ ] Explain buffer objects, mmap, pinning and DMA mapping.
- [ ] Explain command submission, fences and interrupt handling.
- [ ] Explain BARs and MSI-X and how integrated NPUs appear to the OS.

## References
- J. Corbet et al., *Linux Device Drivers* (3rd ed.).
- Linux kernel documentation: DRM, accel subsystem, dma-buf, DMA API.
- github.com/amd/xdna-driver and the in-kernel amdxdna documentation.
