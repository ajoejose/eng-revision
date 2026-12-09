---
title: "Vectorisation"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Vectorisation

> **Prereqs:** [loop analysis and dependence](08-loop-analysis-and-dependence.md), [SIMD and vector](../02-computer-architecture/09-simd-and-vector.md) · **Home of:** auto-vectorisation · **Used by:** [vectorisation and registers](../15-kernels-hpc/03-vectorization-and-registers.md), [instruction selection](11-instruction-selection.md)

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
SIMD units multiply throughput by the vector width (8 FP32 lanes on AVX2, 16 on AVX-512, 512-bit registers on AIE-ML), but only if code uses them. Auto-vectorisation does that without intrinsics, when it can prove it's safe and estimates it's profitable.

## Mental model
Two questions, in order: **legal?** (no dependence the vector version would break) then **profitable?** (cost model says vector cost × iterations/VF < scalar cost).
```
for i: a[i] = b[i] + c[i]        VF = 8
→ for i step 8: a[i:i+8] = b[i:i+8] + c[i:i+8]
  + epilogue/remainder for n % 8
```

## Core concepts
- **Loop vectoriser**: widens each instruction by the vectorisation factor (VF); **interleave count** unrolls further to hide latency. Needs a countable loop and no loop-carried dependence shorter than VF.
- **SLP vectoriser** (superword-level parallelism): finds isomorphic independent scalar ops in straight-line code (`x0=a0+b0; x1=a1+b1; …`) and packs them.
- **VPlan**: LLVM's representation of candidate vectorised loops, used to compare VFs and strategies before committing.
- **Legality blockers and fixes:**

| Blocker | What the compiler does / what you can do |
|---|---|
| Possible aliasing | runtime overlap checks + scalar fallback; `__restrict__` removes them |
| FP reduction | needs reassociation: `-ffast-math` or `-fassociative-math`, or `#pragma clang loop vectorize(assume_safety)` |
| Conditionals | if-conversion to masked/select operations |
| Non-unit stride, gathers | gathers/scatters (slow) or no vectorisation |
| Function calls | only if a vector variant exists (`declare simd`, vector math libs) |
| Unknown trip count | vector body + scalar remainder (or masking/predication on SVE, AVX-512) |

- **Remarks**: `-Rpass=loop-vectorize`, `-Rpass-missed=loop-vectorize`, `-Rpass-analysis=loop-vectorize` (Clang); `-fopt-info-vec-missed` (GCC).
- **Alignment and layout**: structure-of-arrays vectorises; array-of-structures needs shuffles.

## In my work
AIE kernels are mostly hand-vectorised with the AIE API (`aie::vector`, `aie::mmul`) because the compiler can't yet find the best mapping to wide VLIW vector units on its own. MLIR's `vector` dialect does vectorisation at a higher level: `linalg` ops tiled to register-sized tiles become `vector.contract` before reaching LLVM, so legality is known by construction instead of rediscovered from loops.

## Across the industry
| Approach | Example |
|---|---|
| Auto-vectorise loops | LLVM LoopVectorize, GCC |
| Vectorise structured ops | MLIR linalg → vector |
| Explicit SIMD types | `std::simd` (C++26), ISPC, Highway |
| SIMT (no vectorisation needed) | CUDA: hardware groups threads |

## Gotchas
- `-O2` in older GCC didn't enable the vectoriser; check `-O3` or remarks.
- Vectorised FP reductions change summation order, so results differ slightly.
- A vectorised loop with runtime checks can still run scalar if the checks fail.
- Vector width isn't always faster: AVX-512 frequency drops on some older Intel cores.

## Recall
- Q:: What is the vectorisation factor? ;; A:: How many iterations are packed into one vector operation.
- Q:: What is interleaving in LLVM's vectoriser? ;; A:: Unrolling vectorised iterations to hide latency.
- Q:: How does the compiler handle possible aliasing? ;; A:: Runtime overlap checks with a scalar fallback.
- Q:: What is VPlan? ;; A:: LLVM's model of vectorisation plans.
- Q:: Remarks flag in Clang? ;; A:: -Rpass=loop-vectorize.

## You can now…
- [ ] Read vectoriser remarks and fix a missed vectorisation
- [ ] Explain loop vs SLP vectorisation and VF vs interleave
- [ ] List legality blockers and their fixes

## References
- LLVM documentation: Auto-Vectorization in LLVM
- LLVM VPlan documentation
- MLIR vector dialect documentation
