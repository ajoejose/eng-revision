---
title: "Digital logic"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Digital logic

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** gates, flip-flops, clocks, finite state machines, combinational vs sequential, timing basics

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Combinational** logic (gates: AND, OR, NOT, XOR, MUX) computes outputs from current inputs only.
- **Sequential** logic adds state: flip-flops capture inputs on a clock edge; registers are groups of flip-flops.
- A **finite state machine** = state register + next-state logic + output logic (Moore: outputs depend on state; Mealy: on state and inputs).
- **Timing**: the clock period must exceed the longest combinational path (critical path) plus setup time; pipelining shortens that path.
- Hardware is parallel by default: every gate works every cycle, which is why accelerators and FPGAs can do many operations at once.

**Must-know numbers and formulas**
- Max frequency ≈ 1 ÷ (clock-to-Q + critical path delay + setup time).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Combinational vs sequential logic?* — Combinational depends only on current inputs; sequential also depends on stored state updated on clock edges.
2. *What limits clock frequency?* — The critical path: the slowest register-to-register combinational path, plus flip-flop setup and clock-to-Q times.
3. *Moore vs Mealy machine?* — Moore outputs depend only on the current state; Mealy outputs depend on state and current inputs, so they can react a cycle earlier.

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
- Q:: What does a flip-flop do? ;; A:: Stores one bit, updating it from its input on a clock edge.
- Q:: What is a multiplexer? ;; A:: A circuit that selects one of several inputs onto an output using select lines.
- Q:: Define setup time. ;; A:: How long a flip-flop's input must be stable before the clock edge.
- Q:: How does pipelining raise clock frequency? ;; A:: It inserts registers to split a long combinational path into shorter stages.
- Q:: What is a critical path? ;; A:: The longest combinational delay between registers; it sets the minimum clock period.

## You can now…
- [ ] TODO

## References
TODO
