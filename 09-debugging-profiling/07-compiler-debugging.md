---
title: "Debugging compilers"
tier: core
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Debugging compilers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** read after 13 and 14: -print-after-all, -debug-only, opt-bisect-limit, MLIR IR printing flags, mlir-opt and mlir-reduce repros, debugging a crashing pass

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Read after [13 Compilers](../13-compilers/README.md) and [14 MLIR](../14-mlir-ml-compilers/README.md).
- LLVM: `-print-after-all` / `-print-before=pass`, `-debug-only=pass-name` (assertions build), and `-opt-bisect-limit=N` to find which pass breaks a program.
- MLIR: `--mlir-print-ir-after-all`, `--mlir-print-ir-after-failure`, `--mlir-print-ir-before=pass`, `--debug-only=…`; reproduce one step with `mlir-opt`.
- Shrink a failing input with `llvm-reduce`, `mlir-reduce` or `creduce` before debugging.
- For a crash inside a pass: run the tool under gdb, break on the failing assertion or `llvm::report_fatal_error`, and dump IR with `op->dump()`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find which LLVM pass miscompiles a program?* — Use -opt-bisect-limit to binary-search the number of passes run until the output changes from right to wrong; the last pass enabled is the culprit.
2. *How do you reproduce an MLIR pipeline failure?* — Print the IR before the failing pass (or after failure), save it, and run just that pass with mlir-opt.
3. *How do you debug a crash in an MLIR pass?* — Run mlir-opt in gdb on the reduced input, break on the assertion, walk the stack, and call op->dump() to print the IR being transformed.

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
- Q:: LLVM flag to show debug output from one pass? ;; A:: `-debug-only=<pass-name>` (needs an assertions build).
- Q:: MLIR flag to print IR after every pass? ;; A:: --mlir-print-ir-after-all.
- Q:: Tool to reduce a failing LLVM IR file? ;; A:: llvm-reduce.
- Q:: Print an MLIR op from gdb? ;; A:: call op->dump().
- Q:: What does -opt-bisect-limit do? ;; A:: Runs only the first N optimisation passes.

## You can now…
- [ ] TODO

## References
TODO
