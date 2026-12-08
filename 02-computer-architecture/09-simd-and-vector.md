---
title: "SIMD and vector ISAs"
tier: core
crash: 1w
roles: [kernel, compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# SIMD and vector ISAs

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** SSE/AVX/AVX-512/AMX, NEON/SVE/SME, RVV, masking, gather/scatter, intrinsics

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **SIMD** applies one instruction to many data lanes: AVX2 = 8 FP32 per instruction, AVX-512 = 16.
- ISAs: x86 SSE/AVX/AVX-512/AMX, ARM NEON/SVE/SME, RISC-V RVV. SVE and RVV are **vector-length agnostic**: code adapts to the hardware width.
- Compilers auto-vectorise simple loops; intrinsics or libraries are used when they can't (aliasing, complex control flow).
- Obstacles: unaligned or strided data, dependences, branches (use masks), gathers/scatters (slow).
- Matrix extensions (AMX, SME) add tile registers for small matrix multiplies, like a mini tensor core.

**Must-know numbers and formulas**
- AVX-512 FMA peak per core = 2 units × 16 lanes × 2 FLOPs = 64 FP32 FLOPs/cycle (if two FMA units).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What prevents auto-vectorisation?* — Possible aliasing, loop-carried dependences, function calls, complex control flow, or non-contiguous access.
2. *What does vector-length agnostic mean?* — Code doesn't hard-code the vector width; it queries it at runtime, so one binary runs on different hardware widths (SVE, RVV).
3. *How are branches handled in SIMD?* — Compute both sides and blend with a mask, or use masked/predicated instructions.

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
- Q:: FP32 lanes in AVX2 and AVX-512? ;; A:: 8 and 16.
- Q:: What is a gather? ;; A:: A vector load from non-contiguous addresses given by an index vector.
- Q:: What does `restrict` help with? ;; A:: Tells the compiler pointers don't alias, enabling vectorisation.
- Q:: Name ARM's scalable vector extension. ;; A:: SVE (and SME for matrix).
- Q:: What does AMX add to x86? ;; A:: Tile registers and a matrix-multiply unit for int8/bf16.

## You can now…
- [ ] TODO

## References
TODO
