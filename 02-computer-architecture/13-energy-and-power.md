---
title: "Energy and power"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Energy and power

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** energy per operation vs per data movement, why data movement dominates, DVFS, thermal limits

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
- Q:: Dynamic power formula? ;; A:: P ≈ C · V² · f.
- Q:: Roughly how much more energy does DRAM access cost than an FP multiply? ;; A:: Around 100× or more.
- Q:: What is DVFS? ;; A:: Adjusting voltage and frequency at runtime to trade performance for power.
- Q:: Key efficiency metric for accelerators? ;; A:: Performance per watt (e.g. TOPS/W).
- Q:: What is dark silicon? ;; A:: The part of a chip that can't be powered at full speed simultaneously due to power and thermal limits.

## You can now…
- [ ] TODO

## References
TODO
