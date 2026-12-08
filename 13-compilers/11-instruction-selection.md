---
title: "Instruction selection"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Instruction selection

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** SelectionDAG, GlobalISel, pattern matching

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Instruction selection maps IR operations to target instructions, choosing patterns that cover the IR at lowest cost.
- LLVM's **SelectionDAG** builds a DAG per basic block, legalises types and operations, then matches **TableGen** patterns.
- **GlobalISel** works on whole functions with a generic machine IR, aiming for speed and modularity.
- **Legalisation** splits or promotes unsupported types and operations (e.g. 128-bit adds on a 64-bit target).
- Complex instructions (FMA, addressing modes, vector shuffles) are found by matching larger patterns.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *SelectionDAG vs GlobalISel?* — SelectionDAG works per basic block on a DAG with a separate legalisation phase; GlobalISel works on whole functions with generic machine instructions, faster and able to optimise across blocks.
2. *What is legalisation?* — Converting operations and types the target doesn't support into ones it does.
3. *How are patterns described in LLVM?* — In TableGen .td files that map DAG patterns to target instructions.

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
- Q:: What does instruction selection produce? ;; A:: Machine instructions (still with virtual registers).
- Q:: Example of a complex pattern? ;; A:: Fusing multiply and add into an FMA instruction.
- Q:: What is tree covering? ;; A:: Selecting instruction patterns to cover the IR tree at minimum cost.
- Q:: Which LLVM selector is function-wide? ;; A:: GlobalISel.
- Q:: Where are target instructions defined? ;; A:: TableGen files.

## You can now…
- [ ] TODO

## References
TODO
