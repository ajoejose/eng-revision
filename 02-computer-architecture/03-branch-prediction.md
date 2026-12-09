---
title: "Branch prediction"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Branch prediction

> **Prereqs:** [pipelining](02-pipelining.md) · **Home of:** branch prediction · **Used by:** [ILP, OoO and VLIW](04-ilp-ooo-vliw.md), [UB and performance](../06-cpp/13-undefined-behaviour-and-performance.md)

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
Roughly one in five to seven instructions is a branch. A deep pipeline can't wait ~15 cycles for each to resolve, so CPUs guess and execute speculatively. Prediction accuracy is often 95–99%; the remaining mispredictions can still dominate data-dependent code.

## Mental model
```
fetch ──predict (direction + target)──▶ keep fetching speculatively
         ... branch resolves in EX ...
correct → nothing lost        wrong → flush younger instructions, refetch (~15–20 cycles lost)
```

## Core concepts
- **Static prediction**: backward taken / forward not taken; compiler hints (`[[likely]]`, `__builtin_expect`) mostly affect code layout today.
- **Dynamic prediction**:
  - **2-bit saturating counter** per branch: needs two wrong outcomes to flip.
  - **Global history** (gshare): XOR branch address with recent outcomes to capture correlations.
  - **TAGE / perceptron** predictors: multiple history lengths, used in modern cores.
- **BTB** (branch target buffer): predicts the target address; **return stack buffer** for function returns; indirect predictors for virtual calls and switch tables.
- **Cost model**: mispredict rate × penalty. 10% mispredicts on a branch per element at 15 cycles = 1.5 cycles per element.
- **Branchless code**: `cmov`/`csel`, select via masks, `min/max`, lookup tables, arithmetic on booleans. Compilers often if-convert simple cases; vectorised code uses masks naturally.
- **Sorted vs unsorted data**: the classic demo: summing elements > 128 is several times faster on sorted input because the branch becomes predictable.
- **Speculation side effects**: Spectre-class attacks use mispredicted paths to leak data through caches; mitigations (retpolines, barriers) cost performance.

## In my work
GPUs and AIE cores don't predict per lane: GPUs mask divergent lanes (both paths execute), and VLIW cores like AIE use predication and zero-overhead loops. Kernel code therefore avoids data-dependent branches in inner loops and uses selects/masks, the same technique as branchless CPU code.

## Across the industry
| Hardware | Branch handling |
|---|---|
| OoO CPUs | TAGE-class predictors, deep speculation |
| GPUs (SIMT) | divergence → masked execution of both paths |
| VLIW DSP/AIE | predication, hardware loops, exposed branch delay |
| MCUs (Cortex-M) | simple prediction, short pipeline, small penalty |

## Gotchas
- Branchless isn't always faster: it does both computations; for well-predicted branches, branches win.
- Microbenchmarks with repeating patterns train the predictor and hide real costs.
- Virtual calls in hot loops cost indirect-branch prediction slots.

## Recall
- Q:: Cost of a branch misprediction? ;; A:: Roughly 15–20 cycles of flushed work.
- Q:: What is a 2-bit saturating counter? ;; A:: A predictor state that needs two wrong guesses in a row to flip its prediction.
- Q:: How do GPUs handle branches differently? ;; A:: No speculation per thread; divergent lanes in a warp execute both paths with masking.
- Q:: Example of a branchless trick? ;; A:: Use a conditional move or compute a mask and blend results.
- Q:: What does a global history predictor use? ;; A:: The outcomes of recent branches to predict the current one.

## You can now…
- [ ] Explain 2-bit counters, global history, BTB and return stack
- [ ] Estimate misprediction cost for a loop
- [ ] Rewrite a data-dependent branch as branchless code

## References
- Hennessy and Patterson, *Computer Architecture*, chapter 3
- Seznec, A New Case for the TAGE Branch Predictor (MICRO 2011)
- Kocher et al., Spectre Attacks (2019)
