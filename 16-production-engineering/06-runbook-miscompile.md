---
title: "Runbook: triaging a miscompile"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: triaging a miscompile

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** reduce, bisect passes, bisect commits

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
- Q:: Rule out what first? ;; A:: Undefined behaviour in the source.
- Q:: Tool to shrink MLIR input? ;; A:: mlir-reduce.
- Q:: LLVM option to bisect passes? ;; A:: -opt-bisect-limit.
- Q:: Tool to bisect commits? ;; A:: git bisect run.
- Q:: What must the fix include? ;; A:: A regression test.

## You can now…
- [ ] TODO

## References
TODO
