---
title: "Compiler pipeline and LLVM IR"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compiler pipeline and LLVM IR

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** front end, middle end, back end; LLVM IR as a concrete anchor

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A compiler has a **front end** (parse, type-check, build IR), a **middle end** (target-independent optimisation on IR), and a **back end** (instruction selection, scheduling, register allocation, emission).
- **LLVM IR** is a typed, SSA, three-address IR: functions of basic blocks ending in terminators (`br`, `ret`), with `phi` nodes.
- One IR lets many front ends (Clang, Rust, Flang, MLIR) share optimisations and many back ends.
- `clang -O2 -S -emit-llvm` shows the IR; `opt` runs passes; `llc` generates assembly.
- Learn by compiling small functions and reading the IR before and after passes.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do compilers use an intermediate representation?* — It decouples languages from targets (M front ends × N back ends become M + N), and gives one place to implement optimisations.
2. *What does LLVM IR look like?* — Typed SSA instructions like %3 = add i32 %1, %2 inside basic blocks with explicit branches and phi nodes.
3. *What does each part of the pipeline do?* — Front end: language to IR. Middle end: optimise IR. Back end: lower IR to machine code for a target.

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
- Q:: Emit LLVM IR from clang? ;; A:: clang -O2 -S -emit-llvm file.c.
- Q:: Tool to run LLVM passes? ;; A:: opt.
- Q:: Tool to turn IR into assembly? ;; A:: llc.
- Q:: What is a terminator instruction? ;; A:: The last instruction of a basic block that transfers control (br, ret, switch).
- Q:: Is LLVM IR in SSA form? ;; A:: Yes.

## You can now…
- [ ] TODO

## References
TODO
