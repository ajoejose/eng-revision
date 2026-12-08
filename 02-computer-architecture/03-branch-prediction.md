---
title: "Branch prediction"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Branch prediction

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** static vs dynamic prediction, BTB, misprediction cost, branchless code

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Branches would stall the pipeline until resolved; predictors guess the direction and target so fetch continues.
- **Dynamic predictors** learn from history (2-bit counters, global history, TAGE); the **BTB** caches branch targets.
- A **misprediction** flushes speculative work: ~15–20 cycles on modern CPUs.
- Predictable branches (loops, rare errors) are nearly free; data-dependent random branches are expensive.
- Branchless code (conditional moves, masks, `min`/`max`) trades a possible mispredict for a little extra work.

**Must-know numbers and formulas**
- Mispredict penalty ≈ 15–20 cycles on modern out-of-order cores.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is sorting data before a branchy loop faster?* — The branch outcome becomes long runs of the same result, which predictors handle almost perfectly.
2. *What does the BTB do?* — Caches target addresses of taken branches so fetch can redirect before decode.
3. *When should you write branchless code?* — When the branch is data-dependent and unpredictable and both paths are cheap.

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
- Q:: Cost of a branch misprediction? ;; A:: Roughly 15–20 cycles of flushed work.
- Q:: What is a 2-bit saturating counter? ;; A:: A predictor state that needs two wrong guesses in a row to flip its prediction.
- Q:: How do GPUs handle branches differently? ;; A:: No speculation per thread; divergent lanes in a warp execute both paths with masking.
- Q:: Example of a branchless trick? ;; A:: Use a conditional move or compute a mask and blend results.
- Q:: What does a global history predictor use? ;; A:: The outcomes of recent branches to predict the current one.

## You can now…
- [ ] TODO

## References
TODO
