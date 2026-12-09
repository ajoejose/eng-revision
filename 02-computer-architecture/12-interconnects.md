---
title: "Interconnects"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Interconnects

> **Prereqs:** [I/O, interrupts and DMA](11-io-interrupts-dma.md), [memory hierarchy](06-memory-hierarchy.md) · **Home of:** interconnects · **Used by:** [scale-up and scale-out](../11-accelerators/08-scale-up-and-scale-out.md), [heterogeneous SoC](../04-embedded-architecture/08-heterogeneous-soc.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **PCIe** connects CPUs to GPUs, NICs and SSDs: lanes × per-lane rate; Gen5 x16 ≈ 64 GB/s each way.
- **CXL** runs over PCIe's physical layer and adds cache-coherent memory sharing and memory expansion.
- **NVLink** (and AMD Infinity Fabric) link GPUs at far higher bandwidth than PCIe for scale-up.
- On-chip: **AXI** buses and a **network-on-chip (NoC)** connect blocks (Versal has a hardened NoC).
- **Chiplets** split a large design into dies on one package connected by short, wide links (e.g. UCIe).

**Must-know numbers and formulas**
- PCIe Gen4 x16 ≈ 32 GB/s, Gen5 ≈ 64 GB/s, Gen6 ≈ 128 GB/s each way (approx.).
- NVLink 4 (H100) = 900 GB/s per GPU total, 450 GB/s each way (NVIDIA datasheet); NVLink 5 (Blackwell) = 1.8 TB/s.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why does GPU-to-GPU bandwidth matter for LLMs?* — Tensor-parallel layers exchange activations every layer; PCIe-level bandwidth would make communication dominate.
2. *What does CXL add over PCIe?* — Coherent caching of host memory by devices and memory expansion/pooling.
3. *Why chiplets?* — Better yields and mixing process nodes, at the cost of die-to-die bandwidth and latency.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Compute keeps getting faster; moving data between chips, dies and blocks often limits the system. Knowing link bandwidths tells you whether a design is feasible: whether weights can stream from host memory, whether model parallelism will scale, whether an accelerator is starved by its PCIe link.

## Mental model
Bandwidth falls and energy per bit rises with distance:
```
on-die wires / NoC         ≫ TB/s aggregate, ~0.1 pJ/bit
die-to-die (chiplets, UCIe) TB/s,            < 1 pJ/bit
NVLink / Infinity Fabric    0.4–1.8 TB/s per GPU
PCIe Gen5 x16               ~64 GB/s each way
Ethernet / InfiniBand NIC   50–100 GB/s (400–800 Gb/s)
```

## Core concepts
- **PCIe**: serial lanes, packet-based; per-lane raw rate doubles each generation (Gen4 16 GT/s, Gen5 32 GT/s, Gen6 64 GT/s with PAM4 + FLIT). x16 each way ≈ 32 / 64 / 128 GB/s. DMA-capable, memory-mapped BARs, MSI-X interrupts; host↔device copies use it.
- **CXL** (on PCIe 5/6 PHY): CXL.io (PCIe-like), CXL.cache (device caches host memory coherently), CXL.mem (host uses device-attached memory). Uses: memory expansion and pooling, coherent accelerators.
- **NVLink / NVSwitch**: GPU-to-GPU; NVLink 4 = 900 GB/s per H100 (450 each way), NVLink 5 = 1.8 TB/s per Blackwell GPU; NVSwitch makes all-to-all domains (8 GPUs per HGX node, 72 in NVL72). AMD **Infinity Fabric** links MI300X GPUs in a node and chiplets on a package.
- **On-chip buses**: Arm **AMBA**: AXI4 (memory-mapped, bursts, separate read/write channels), AXI4-Lite (simple registers), AXI4-Stream (unidirectional data streams, no addresses); ACE/CHI for coherence.
- **Network-on-chip**: packet-switched routers connecting many blocks; Versal's hardened NoC connects PS, PL, AIE and DDR controllers with QoS.
- **Chiplets**: several dies on one package (MI300X: XCDs + IODs; Blackwell: two dies joined by a 10 TB/s link); standards like **UCIe** for die-to-die.
- **Latency matters too**: PCIe round trip ~1 µs, NVLink lower, on-die tens of ns.

## In my work
Inside XDNA the AIE array connects through stream switches and the shim/NoC to system memory; outside, the NPU shares LPDDR5X with CPU and GPU rather than having its own HBM. On Versal, AXI4-Stream between PL and AIE and the NoC to DDR are the data paths a design must budget.

## Across the industry
| Link | Typical bandwidth |
|---|---|
| PCIe Gen5 x16 | ~64 GB/s each way |
| CXL 2.0/3.x | PCIe 5/6 rates + coherence |
| NVLink 4 / 5 | 900 GB/s / 1.8 TB/s per GPU (total) |
| TPU v5p ICI | 1,200 GB/s bidirectional per chip |
| UCIe | die-to-die, TB/s per mm of edge |

## Gotchas
- Vendor numbers are often bidirectional totals; per direction is half.
- PCIe effective bandwidth is ~80–90% of raw after protocol overhead.
- Host↔device copies that aren't overlapped with compute show up directly in latency.

## Recall
- Q:: PCIe Gen5 x16 bandwidth? ;; A:: About 64 GB/s each direction.
- Q:: What is a NoC? ;; A:: A packet-switched network connecting blocks on a chip.
- Q:: What is AXI? ;; A:: Arm's on-chip bus protocol family (AXI4, AXI-Lite, AXI-Stream).
- Q:: Scale-up vs scale-out? ;; A:: Scale-up: tightly linked accelerators in one node or domain (NVLink); scale-out: across nodes over a network.
- Q:: What is UCIe? ;; A:: A standard die-to-die interconnect for chiplets.

## You can now…
- [ ] Quote PCIe, NVLink and network bandwidths and compare them
- [ ] Explain AXI4, AXI-Lite and AXI-Stream and where each is used
- [ ] Explain CXL's three protocols and why chiplets need die-to-die links

## References
- PCI-SIG specification overviews
- CXL Consortium specification overview
- Arm AMBA AXI and ACE protocol specification
- NVIDIA NVLink documentation
- AMD Versal NoC architecture (AM011)
- UCIe specification overview
