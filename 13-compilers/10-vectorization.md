---
title: "Vectorisation"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Vectorisation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** loop vs SLP vectorisation, VPlan, cost models

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Loop vectorisation** turns iterations into SIMD lanes (needs no loop-carried dependences, known strides).
- **SLP vectorisation** packs similar independent scalar operations in straight-line code into vector operations.
- LLVM's loop vectoriser uses **VPlan** to model vectorisation choices and a **cost model** to pick vector and interleave factors.
- Blockers: possible aliasing (runtime checks may be added), reductions needing reassociation (FP needs fast-math), complex control flow, calls.
- Check results with optimisation remarks (`-Rpass=loop-vectorize`, `-Rpass-missed=…`).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Loop vs SLP vectorisation?* — Loop vectorisation spreads loop iterations across lanes; SLP finds parallel scalar operations within a basic block and combines them.
2. *Why won't a floating-point sum loop vectorise by default?* — Vectorising reorders the additions, which changes rounding; the compiler needs permission (-ffast-math or reassociation flags or pragmas).
3. *How do you see why a loop wasn't vectorised?* — Use -Rpass-missed=loop-vectorize (Clang) or -fopt-info-vec-missed (GCC).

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
- Q:: What is the vectorisation factor? ;; A:: How many iterations are packed into one vector operation.
- Q:: What is interleaving in LLVM's vectoriser? ;; A:: Unrolling vectorised iterations to hide latency.
- Q:: How does the compiler handle possible aliasing? ;; A:: Runtime overlap checks with a scalar fallback.
- Q:: What is VPlan? ;; A:: LLVM's model of vectorisation plans.
- Q:: Remarks flag in Clang? ;; A:: -Rpass=loop-vectorize.

## You can now…
- [ ] TODO

## References
TODO
