---
title: "Virtualisation"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Virtualisation

> **Prereqs:** [OS basics](01-os-basics.md), [Linux internals](10-linux-internals.md), [virtual memory hardware](../02-computer-architecture/08-virtual-memory-hardware.md) · **Home of:** VMs, containers and device sharing · **Used by:** [getting hardware](../08-build-and-codebases/08-getting-hardware.md)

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
Cloud accelerators are always reached through some virtualisation: a VM with a passed-through GPU, a container on a shared node, a partitioned GPU slice. Knowing the layers explains performance differences, driver requirements and why some features (profilers, P2P) don't work in a given setup.

## Mental model
```
VM:         app → guest OS kernel → hypervisor (KVM/Xen/ESXi) → hardware      (own kernel, strong isolation)
container:  app → host kernel (namespaces + cgroups) → hardware               (shared kernel, light)
device:     emulated → virtio (para-virtual) → SR-IOV VF → full passthrough (VFIO)   (slower ← → faster)
```

## Core concepts
- **Type 1** hypervisors run on hardware (KVM in Linux, Xen, ESXi, Hyper-V); **type 2** run on a host OS (VirtualBox, VMware Workstation).
- **CPU virtualisation**: VT-x/AMD-V let guests run natively until privileged events cause VM exits; Arm uses EL2 for the hypervisor.
- **Memory virtualisation**: **nested/extended page tables** (EPT/NPT, Arm stage-2) do guest-virtual → guest-physical → host-physical in hardware; TLB misses cost more (two-dimensional walks), so huge pages matter more in VMs.
- **Devices**:
  - emulation (QEMU, slow),
  - **virtio** (para-virtualised, guest knows it's virtual),
  - **VFIO passthrough** (whole device to one VM via IOMMU, near-native),
  - **SR-IOV** (device exposes many virtual functions, each assignable),
  - mediated devices / vendor vGPU (time-sliced sharing).
- **GPU partitioning**: NVIDIA **MIG** (A100/H100: up to 7 hardware-isolated instances with own memory and SMs), time-slicing, MPS (shared contexts); AMD MI300X supports partition modes (compute and memory partitions, e.g. CPX/NPS) and SR-IOV for virtualisation.
- **Containers**: namespaces + cgroups + layered images; accelerator access via device nodes and runtime hooks (NVIDIA Container Toolkit, ROCm container support); driver lives on the host, user-space libraries in the image must match it.
- **Confidential computing**: AMD SEV-SNP, Intel TDX, NVIDIA H100 confidential mode encrypt VM memory against the host.

## In my work
Running the NPU stack in CI usually means containers on hosts with the `amdxdna` driver and firmware installed; the container brings XRT/user-space and the toolchain, and gets `/dev/accel/…` passed in. Mismatched user-space and kernel driver versions are the usual failure.

## Across the industry
| Setup | Typical use |
|---|---|
| VM + passthrough GPU | cloud GPU instances (AWS, GCP, Azure) |
| MIG / partitions | multi-tenant inference on one GPU |
| Kubernetes + device plugins | scheduling GPUs/NPUs to containers |
| Firecracker microVMs | serverless isolation |

## Gotchas
- Profilers and performance counters may be unavailable or restricted inside VMs.
- P2P (GPU-to-GPU) and GPUDirect RDMA need IOMMU/ACS settings that virtual setups often disable.
- Containers don't isolate the kernel: a kernel/driver bug affects all tenants.

## Recall
- Q:: Type 1 vs type 2 hypervisor? ;; A:: Type 1 runs on bare metal; type 2 runs on a host OS.
- Q:: What is virtio? ;; A:: A standard for para-virtualised devices.
- Q:: What does VFIO do? ;; A:: Lets user space or VMs safely own a device via the IOMMU (passthrough).
- Q:: What are nested page tables? ;; A:: Hardware two-level translation (guest virtual → guest physical → host physical).
- Q:: What is NVIDIA MIG? ;; A:: Multi-Instance GPU: hardware partitioning of one GPU into isolated instances.

## You can now…
- [ ] Compare type 1/type 2 hypervisors, VMs and containers
- [ ] Explain nested page tables and their TLB cost
- [ ] Choose passthrough, SR-IOV, MIG or containers for sharing an accelerator

## References
- OSTEP appendix on virtual machines
- Linux kernel documentation: KVM and VFIO
- NVIDIA MIG user guide
- AMD Instinct MI300X partitioning documentation
