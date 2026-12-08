---
title: "Bufferization"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Bufferization

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** one-shot bufferization, in-place analysis, destination-passing style

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Bufferization** converts tensor SSA values into memref buffers so code can run on real memory.
- **One-Shot Bufferize** analyses the whole function to decide which tensor ops can write **in place** and which need a copy.
- **Destination-passing style (DPS)**: ops take an output ("init") tensor that becomes the buffer they write into, making in-place reuse explicit.
- Conflicts (reading a value after an in-place write to it) force copies; good IR ordering avoids them.
- Function boundaries need layout choices for memref arguments and results.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is destination-passing style?* — Ops receive the tensor they'll write their result into (outs/init operands), so bufferization can reuse that buffer instead of allocating.
2. *When does bufferization insert a copy?* — When writing in place would overwrite a value still read later (a read-after-write conflict).
3. *Why bufferize late?* — Tensor-level IR has no aliasing, so fusion and tiling are simpler before memory is introduced.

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
- Q:: Pass name for whole-program bufferization? ;; A:: one-shot-bufferize.
- Q:: What does an in-place write mean? ;; A:: Reusing the operand's buffer for the result.
- Q:: What does DPS stand for? ;; A:: Destination-passing style.
- Q:: What produces an allocation in bufferized IR? ;; A:: memref.alloc (or alloca).
- Q:: What's the tensor equivalent of writing into part of a buffer? ;; A:: tensor.insert_slice.

## You can now…
- [ ] TODO

## References
TODO
