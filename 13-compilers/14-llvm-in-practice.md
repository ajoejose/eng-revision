---
title: "LLVM in practice"
tier: core
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LLVM in practice

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** pass manager, opt and llc, TableGen, an out-of-tree pass, Peano/llvm-aie

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The **new pass manager** runs passes over modules, functions and loops with analysis caching.
- Write a pass as a class with `run(Function &F, FunctionAnalysisManager &AM)`, register it with a plugin, and run it with `opt -passes=…`.
- **TableGen** generates instruction tables, patterns and options from .td files.
- Test with **lit** + **FileCheck**: input IR plus CHECK lines for the expected output.
- **Peano (llvm-aie)** is an open LLVM back end for AMD AI Engine cores, used by the mlir-aie flow.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you write and run an out-of-tree LLVM pass?* — Implement a PassInfoMixin with run(), register it in a plugin via llvmGetPassPluginInfo, build it as a shared library, then opt -load-pass-plugin=lib.so -passes=mypass in.ll.
2. *What is FileCheck for?* — Checking that tool output matches patterns in the test file's CHECK lines.
3. *Why does LLVM use TableGen?* — To generate large, repetitive tables (instructions, registers, patterns) from concise declarative descriptions.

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
- Q:: Run specific passes with opt? ;; A:: opt -passes='instcombine,loop-unroll' in.ll.
- Q:: What does an analysis manager do? ;; A:: Computes and caches analyses for passes, invalidating them when IR changes.
- Q:: Test runner in LLVM? ;; A:: lit.
- Q:: Open LLVM back end for AIE? ;; A:: Peano (llvm-aie).
- Q:: Where are LLVM's target descriptions? ;; A:: TableGen .td files under lib/Target.

## You can now…
- [ ] TODO

## References
TODO
