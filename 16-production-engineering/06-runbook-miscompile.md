---
title: "Runbook: triaging a miscompile"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: triaging a miscompile

> **Prereqs:** [compiler debugging](../09-debugging-profiling/07-compiler-debugging.md), [compiler testing](01-compiler-testing.md) · **Home of:** miscompile runbook · **Used by:** [numerical validation](02-numerical-validation.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- 1. **Confirm**: reproduce, compare against a reference, check it isn't UB in the source or a tolerance issue.
- 2. **Reduce** the input (llvm-reduce, mlir-reduce, creduce) to a minimal failing case.
- 3. **Find the pass**: `-opt-bisect-limit` (LLVM) or print IR after each pass (MLIR) and diff.
- 4. **Find the commit**: `git bisect` with a scripted check.
- 5. **Fix and protect**: fix the pass, add the reduced case as a lit test.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Wrong output only at -O2. What are the first suspects?* — Undefined behaviour in the source being exploited, a real compiler bug, or a numerical difference within tolerance; check with sanitizers and a reference first.
2. *How do you find the faulty pass?* — Bisect the pass pipeline: -opt-bisect-limit for LLVM, or print IR after every pass and find the first incorrect transformation.
3. *What goes into the fix PR?* — The fix plus the reduced test case as a regression test.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
A miscompile (the compiler produces wrong code from correct input) is the most expensive kind of compiler bug: silent wrong answers. A fixed procedure gets from "outputs are wrong" to "this pass, this commit, this line" quickly.

## Mental model
Shrink everything: the **input** (reduce), the **pipeline** (which pass), the **history** (which commit). Each step halves the search space.
```
wrong output → confirm → reduce input → bisect passes → bisect commits → fix + lit test
```

## Core concepts
**1. Confirm.** Reproduce deterministically. Compare against an independent reference (interpreter, CPU path, -O0, NumPy). Rule out: UB in the source (run with sanitizers / `-fwrapv`), numerical tolerance (FP reassociation, different reduction order), uninitialised data, a runtime/driver bug (same binary on another device).

**2. Reduce the input.**
- LLVM IR: `llvm-reduce --test=check.sh input.ll` (the script returns 0 when the bug still reproduces).
- MLIR: `mlir-reduce` with a test script; or manually delete ops and rerun.
- C/C++: `creduce` / `cvise`.
- Models: bisect the graph (run the first half on reference, the rest compiled) to find the failing op.

**3. Find the pass.**
- LLVM: `-opt-bisect-limit=N` (binary search N), `-print-after-all`, `-print-changed`.
- MLIR: `--mlir-print-ir-after-all` (with `--mlir-print-ir-module-scope`), run the pipeline a pass at a time with `mlir-opt`, diff the IR around the suspect pass. `--mlir-disable-threading` for deterministic output.
- Turn passes off one by one if the pipeline exposes flags.

**4. Find the commit.** `git bisect start BAD GOOD; git bisect run ./check.sh`.

**5. Fix and protect.** Understand why the transformation was illegal (missing precondition, wrong alias/effect assumption, overflow, wrong layout). Add the reduced case as a lit/FileCheck test, and consider a verifier check to catch the class of bug.

## In my work
NPU miscompiles often look like "garbage in a few tiles": a wrong DMA stride or a lock count off by one in a lowering pass. Running the same model through a simulator or CPU reference, then comparing tile by tile, localises it to a kernel; printing IR after the data-movement passes then usually shows the bad access pattern directly.

## Across the industry
| Tool | Purpose |
|---|---|
| Alive2 | prove LLVM peephole transformations correct |
| Csmith / YARPGen | random program generators that find miscompiles |
| llvm-reduce, mlir-reduce, cvise | test-case reduction |
| opt-bisect-limit, debug counters | pass/transform bisection |

## Gotchas
- A "miscompile" that disappears with sanitizers or `-fwrapv` is probably UB in the source.
- Non-deterministic failures: check threading, uninitialised memory, races in runtime.
- Reduce with a precise check (exact wrong value), or the reducer finds a different bug.

## Recall
- Q:: Rule out what first? ;; A:: Undefined behaviour in the source.
- Q:: Tool to shrink MLIR input? ;; A:: mlir-reduce.
- Q:: LLVM option to bisect passes? ;; A:: -opt-bisect-limit.
- Q:: Tool to bisect commits? ;; A:: git bisect run.
- Q:: What must the fix include? ;; A:: A regression test.

## You can now…
- [ ] Run the five-step miscompile procedure
- [ ] Use llvm-reduce or mlir-reduce with an interestingness script
- [ ] Bisect passes with opt-bisect-limit or IR printing

## References
- LLVM documentation: How to submit an LLVM bug report (bugpoint/llvm-reduce)
- MLIR documentation: mlir-reduce and debugging tips
- Lopes et al., Alive2 (PLDI 2021)
- Yang et al., Finding and Understanding Bugs in C Compilers (Csmith, PLDI 2011)
