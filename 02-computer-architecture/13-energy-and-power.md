---
title: "Energy and power"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Energy and power

> **Prereqs:** [memory hierarchy](06-memory-hierarchy.md), [digital logic](../01-foundations/02-digital-logic.md) · **Home of:** energy and power · **Used by:** [why accelerators](../11-accelerators/01-why-accelerators.md), [heterogeneous SoC](../04-embedded-architecture/08-heterogeneous-soc.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Energy, not just speed, limits modern chips: power = energy per op × ops per second.
- **Moving data costs far more than computing on it**: a DRAM access uses ~100× the energy of an FP multiply.
- That's why accelerators keep data in local SRAM, reuse it, and use narrow data types.
- **DVFS** (dynamic voltage and frequency scaling): dynamic power ∝ C·V²·f, so lower voltage saves a lot.
- Thermal limits mean not all transistors can run at full speed at once (dark silicon); performance per watt is the key metric.

**Must-know numbers and formulas**
- Dynamic power ≈ C · V² · f.
- 45 nm: FP32 multiply ≈ 3.7 pJ, 32-bit DRAM read ≈ 640 pJ (Horowitz).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do accelerators win on energy efficiency?* — They cut data movement (local scratchpads, reuse, dataflow) and control overhead, which dominate a CPU's energy per operation.
2. *Why does lowering voltage save so much power?* — Dynamic power scales with V², and lower voltage also allows lower leakage.
3. *Why int8 for inference?* — Smaller multipliers and half the data movement of 16-bit, so much less energy per operation.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Every chip has a power and thermal limit: a laptop NPU a few watts, a datacenter GPU ~700–1,000 W. Within that budget, performance = operations per joule. That's why data movement, data types and voltage matter as much as clock speed.

## Mental model
```
power (W) = energy per operation (J) × operations per second
energy ladder (45 nm, Horowitz 2014, approx.):
  8-bit add 0.03 pJ │ 32-bit FP mult 3.7 pJ │ 32-bit SRAM read (8 KB) 5 pJ │ 32-bit DRAM read 640 pJ
```
Moving a value from DRAM costs ~100× more than multiplying it. Efficient design = compute near the data, reuse it, keep it small.

## Core concepts
- **Dynamic power** ≈ α · C · V² · f (α activity factor, C switched capacitance). **Static (leakage) power** grows with temperature and transistor count.
- **DVFS**: lower f allows lower V; since power ∝ V²·f, a 20% frequency cut can save ~40–50% power. Race-to-idle vs slow-and-steady depends on leakage.
- **End of Dennard scaling** (~2005): voltage stopped dropping with transistor size, so power density rose; clock speeds plateaued; multicore and specialisation followed.
- **Dark silicon**: not all of a chip can switch at full speed simultaneously; specialised units that are idle most of the time are "free".
- **Data movement dominates**: register < SRAM < on-chip network < HBM/DRAM < off-package link, each step roughly an order of magnitude more energy per bit.
- **Precision**: multiplier energy grows roughly with bits²; INT8 MACs are far cheaper than FP32, and moving 1 byte instead of 4 cuts memory energy 4×.
- **Metrics**: TOPS/W (peak) and, better, inferences per joule or tokens per joule on real workloads; TDP vs actual power under load.
- **Power management**: clock gating (stop clocks to idle blocks), power gating (cut supply), per-domain DVFS, thermal throttling.

## In my work
XDNA's value proposition is performance per watt: running inference on the AIE-ML array instead of the CPU or iGPU at a fraction of the power keeps laptops cool and on battery. Compiler choices directly affect energy: fewer DRAM round trips (fusion, tiling for reuse) save more energy than faster math.

## Across the industry
| Device | Power envelope (approx.) |
|---|---|
| MCU with NPU | milliwatts |
| Laptop NPU | a few watts |
| Phone SoC | ~5–10 W sustained |
| H100 SXM | up to 700 W |
| B200 | ~1,000 W |

## Gotchas
- Peak TOPS/W at low utilisation is meaningless; measure on the workload.
- Benchmarks on laptops are throttled by thermals after a few seconds; measure sustained performance.
- Lower frequency doesn't help if the workload is memory-bound and DRAM dominates energy.

## Recall
- Q:: Dynamic power formula? ;; A:: P ≈ C · V² · f.
- Q:: Roughly how much more energy does DRAM access cost than an FP multiply? ;; A:: Around 100× or more.
- Q:: What is DVFS? ;; A:: Adjusting voltage and frequency at runtime to trade performance for power.
- Q:: Key efficiency metric for accelerators? ;; A:: Performance per watt (e.g. TOPS/W).
- Q:: What is dark silicon? ;; A:: The part of a chip that can't be powered at full speed simultaneously due to power and thermal limits.

## You can now…
- [ ] Use the energy ladder to argue for reuse and low precision
- [ ] Apply P ≈ C·V²·f to explain DVFS
- [ ] Explain dark silicon and why it favours specialised units

## References
- M. Horowitz, Computing's energy problem (ISSCC 2014)
- Esmaeilzadeh et al., Dark Silicon and the End of Multicore Scaling (ISCA 2011)
- Hennessy and Patterson, *Computer Architecture*, chapter 1
