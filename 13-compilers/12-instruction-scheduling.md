---
title: "Instruction scheduling"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Instruction scheduling

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** list scheduling, VLIW slot packing, modulo scheduling (II, MRT)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Scheduling orders instructions to hide latencies and use functional units well, respecting dependences.
- **List scheduling** fills each cycle with ready instructions chosen by priority (critical path).
- **VLIW** targets (AIE, DSPs) need the compiler to pack operations into instruction slots each cycle: scheduling decides performance directly.
- **Modulo scheduling** software-pipelines loops: find the minimum **initiation interval (II)** limited by resources (ResMII) and recurrences (RecMII), with a modulo reservation table.
- Scheduling interacts with register allocation: aggressive scheduling raises register pressure.

**Must-know numbers and formulas**
- MII = max(ResMII, RecMII); ResMII = ⌈ops per resource ÷ units⌉.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What limits a loop's initiation interval?* — Resources (how many operations of each kind fit per cycle) and recurrences (loop-carried dependence chains' latency ÷ distance).
2. *Why does scheduling matter more on VLIW?* — There's no out-of-order hardware: idle slots in the compiler's schedule are lost cycles.
3. *How does scheduling interact with register allocation?* — Moving loads earlier hides latency but keeps more values live, which can cause spills; compilers balance the two.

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
- Q:: What is the II? ;; A:: Cycles between starting successive loop iterations.
- Q:: What is a modulo reservation table? ;; A:: Resource usage per cycle modulo II, used to place operations.
- Q:: Priority used by list scheduling? ;; A:: Critical path length (or similar heuristics).
- Q:: What does RecMII depend on? ;; A:: Latency of loop-carried dependence cycles.
- Q:: LLVM's software pipeliner? ;; A:: MachinePipeliner.

## You can now…
- [ ] TODO

## References
TODO
