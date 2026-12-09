---
title: "Interconnects"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Interconnects

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** PCIe, CXL, NVLink, AXI, network-on-chip, chiplets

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
- Q:: PCIe Gen5 x16 bandwidth? ;; A:: About 64 GB/s each direction.
- Q:: What is a NoC? ;; A:: A packet-switched network connecting blocks on a chip.
- Q:: What is AXI? ;; A:: Arm's on-chip bus protocol family (AXI4, AXI-Lite, AXI-Stream).
- Q:: Scale-up vs scale-out? ;; A:: Scale-up: tightly linked accelerators in one node or domain (NVLink); scale-out: across nodes over a network.
- Q:: What is UCIe? ;; A:: A standard die-to-die interconnect for chiplets.

## You can now…
- [ ] TODO

## References
TODO
