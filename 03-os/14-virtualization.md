---
title: "Virtualisation"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Virtualisation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** type 1 vs type 2 hypervisors, containers vs VMs, SR-IOV and passthrough

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Hypervisors** run virtual machines: **type 1** on bare metal (KVM, Xen, ESXi), **type 2** on a host OS (VirtualBox).
- Hardware support (VT-x/AMD-V, nested page tables) makes VMs near-native for CPU and memory.
- **Containers** share the host kernel (namespaces + cgroups): lighter and faster to start than VMs, with weaker isolation.
- Devices in VMs: emulated, para-virtualised (virtio), **passthrough** (VFIO) or shared via **SR-IOV** virtual functions.
- Clouds share GPUs and NPUs by passthrough, SR-IOV, or time/space partitioning (e.g. NVIDIA MIG).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *VM vs container?* — A VM virtualises hardware and runs its own kernel (strong isolation); a container is an isolated process on the shared host kernel (light, fast).
2. *What is SR-IOV?* — A PCIe feature letting one device present multiple virtual functions that can be assigned to different VMs.
3. *How do clouds share one GPU?* — Passthrough of whole GPUs, SR-IOV/vGPU, or hardware partitioning such as MIG.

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
- Q:: Type 1 vs type 2 hypervisor? ;; A:: Type 1 runs on bare metal; type 2 runs on a host OS.
- Q:: What is virtio? ;; A:: A standard for para-virtualised devices.
- Q:: What does VFIO do? ;; A:: Lets user space or VMs safely own a device via the IOMMU (passthrough).
- Q:: What are nested page tables? ;; A:: Hardware two-level translation (guest virtual → guest physical → host physical).
- Q:: What is NVIDIA MIG? ;; A:: Multi-Instance GPU: hardware partitioning of one GPU into isolated instances.

## You can now…
- [ ] TODO

## References
TODO
