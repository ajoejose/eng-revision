---
title: "Layers and operators"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Layers and operators

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** linear, conv, norm, activation, attention ops and their FLOP and byte profiles

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Linear/matmul** layers dominate FLOPs (compute-bound when large); **elementwise** ops (activations, adds) and **normalisations** are memory-bound.
- Convolutions are matmul-like (im2col view); attention combines matmuls with softmax.
- **Reductions** (sum, mean, softmax denominators, norms) need cross-element communication.
- Data-movement ops (reshape, transpose, concat, gather) do no math but can cost real time.
- Fusing memory-bound ops into neighbouring matmuls removes round trips to memory.

**Must-know numbers and formulas**
- Linear layer (batch B, in K, out N): 2·B·K·N FLOPs, reads K·N weights.
- Elementwise op on n FP16 values: n FLOPs vs 4n bytes → AI ≈ 0.25.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Which ops are compute-bound and which memory-bound?* — Large matmuls and convolutions are compute-bound; elementwise ops, normalisations, softmax and data movement are memory-bound.
2. *Why fuse an activation into the preceding matmul?* — The activation is memory-bound; applying it in the matmul's epilogue avoids writing and re-reading the whole output.
3. *Why can transposes and reshapes be expensive?* — They may force a real memory copy with poor access patterns, using bandwidth without doing math.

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
- Q:: FLOPs of a linear layer for batch B? ;; A:: 2·B·K·N.
- Q:: Arithmetic intensity of elementwise ops? ;; A:: Very low, well under 1 FLOP per byte.
- Q:: What is a reduction op? ;; A:: One that combines many elements into fewer (sum, max, mean).
- Q:: Which op class dominates transformer FLOPs? ;; A:: Matrix multiplies.
- Q:: What is an epilogue? ;; A:: Work fused at the end of a matmul kernel, such as bias, activation or quantisation.

## You can now…
- [ ] TODO

## References
TODO
