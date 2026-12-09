---
title: "Why accelerators"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Why accelerators

> **Prereqs:** [CPU microarchitecture](../02-computer-architecture/04-ilp-ooo-vliw.md), [memory hierarchy](../02-computer-architecture/06-memory-hierarchy.md) · **Home of:** why accelerators exist · **Used by:** [dataflow taxonomy](02-dataflow-taxonomy.md), [hardware map](../17-industry-landscape/01-hardware-map.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- General-purpose CPUs spend most energy on instruction fetch, decode, scheduling and caches, not on arithmetic.
- ML workloads are dense, regular linear algebra with lots of **data reuse**, so specialised hardware can do the same math with far less overhead.
- Accelerators win by: many simple compute units, **matrix units**, **software-managed on-chip memory**, low-precision data types, and dataflow that keeps data close.
- The cost: less flexibility, and a heavy burden on compilers and kernel writers to map workloads well.
- Spectrum: CPU → GPU (programmable, throughput) → NPU/TPU (specialised dataflow) → fixed-function ASIC.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why are accelerators more energy efficient than CPUs for ML?* — They cut per-operation overhead (control, caches, speculation) and data movement, using wide matrix units, local SRAM and narrow types.
2. *What's the main trade-off of an NPU vs a GPU?* — Better performance per watt on supported operations, but less flexibility and a less mature software stack, so new operators and models are harder to support.
3. *Why does the compiler matter more for accelerators?* — With no caches or out-of-order hardware to hide mistakes, tiling, data movement and scheduling decided at compile time determine performance.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Moore's-law scaling kept making CPUs faster until power, not transistors, became the limit (end of Dennard scaling, mid-2000s). Since then, more performance per watt comes mainly from **specialisation**: hardware that does one class of work with less overhead.

## Mental model
Energy per operation (Horowitz, ISSCC 2014, 45 nm, approximate):
```
8-bit integer add         ~0.03 pJ
32-bit float multiply     ~3.7 pJ
read 32 bits, small SRAM  ~5 pJ
read 32 bits from DRAM    ~640 pJ
CPU instruction overhead  tens of pJ (fetch, decode, rename, schedule)
```
The arithmetic is cheap. Control and data movement cost 10–1000× more. Accelerators cut both: one instruction drives thousands of MACs, and data is reused from nearby memory.

## Core concepts
- **Amortise control**: a matrix unit does a whole tile (e.g. 128×128 on TPU before v6e) per instruction; SIMT shares one instruction across a warp.
- **Reuse data**: matmul does O(n³) work on O(n²) data; keeping tiles on-chip turns DRAM traffic into SRAM traffic.
- **Software-managed memory**: scratchpads (AIE local memory, TPU VMEM, GPU shared memory) avoid cache tag and coherence overhead; the compiler decides placement.
- **Low precision**: an 8-bit multiplier is several times smaller and cheaper than FP32; BF16, FP8, INT8, INT4 multiply throughput accordingly.
- **Dataflow and spatial layout**: data moves between neighbouring units instead of through a shared memory.
- **The price**: less flexibility and a hard compiler problem: tiling, scheduling, layout, data movement all become software's job.

```
flexible ←———————————————————————————————→ efficient
CPU      GPU (SIMT)      NPU / TPU       fixed-function ASIC
```

## In my work
XDNA is near the efficient end: no caches, no hardware thread scheduling, explicit DMAs and locks. That's why it reaches high TOPS per watt in a laptop, and also why the compiler and kernel team does so much of the work a GPU does in hardware.

## Across the industry
| Design | Where the efficiency comes from |
|---|---|
| GPU | SIMT amortises control; Tensor Cores for matmul |
| TPU | large systolic arrays, compiler-managed VMEM |
| AIE / XDNA | VLIW SIMD tiles, local memory, explicit dataflow |
| Cerebras / Groq | everything in on-chip SRAM, no DRAM in the hot loop |

## Gotchas
- Peak TOPS assumes perfect mapping; utilisation is the real metric.
- Specialisation bets on workloads staying similar; a shift (e.g. new attention variants) can strand hardware.
- Most of an accelerator's value is delivered by its compiler and libraries.

## Recall
- Q:: Where does most CPU energy go? ;; A:: Control overhead and data movement rather than arithmetic.
- Q:: Three key accelerator features? ;; A:: Matrix units, software-managed on-chip memory, low-precision types.
- Q:: What property of ML workloads helps accelerators? ;; A:: Regular, dense computation with high data reuse.
- Q:: Spectrum from flexible to specialised? ;; A:: CPU, GPU, NPU/TPU, fixed-function ASIC.
- Q:: Main software burden of accelerators? ;; A:: Mapping and scheduling work and data movement efficiently.

## You can now…
- [ ] Explain with energy numbers why specialisation wins
- [ ] List the five sources of accelerator efficiency
- [ ] Explain what the compiler has to take over from hardware

## References
- M. Horowitz, Computing's energy problem (ISSCC 2014)
- Hennessy and Patterson, A New Golden Age for Computer Architecture (CACM 2019)
- Jouppi et al., In-Datacenter Performance Analysis of a TPU (ISCA 2017)
