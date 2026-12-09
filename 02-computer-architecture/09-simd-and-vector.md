---
title: "SIMD and vector ISAs"
tier: core
crash: 1w
roles: [kernel, compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# SIMD and vector ISAs

> **Prereqs:** [ISA](01-isa.md), [ILP and VLIW](04-ilp-ooo-vliw.md) · **Home of:** SIMD and vector ISAs · **Used by:** [vectorisation and registers](../15-kernels-hpc/03-vectorization-and-registers.md), [vectorisation (compiler)](../13-compilers/10-vectorization.md)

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

Most of a modern CPU's arithmetic throughput comes from SIMD: one instruction operating on 8, 16 or more values. Code that doesn't vectorise uses a small fraction of the hardware. The same idea (wide vector units) is at the heart of AIE cores and GPU tensor operations, so understanding SIMD is the bridge from scalar code to accelerator kernels.

## Mental model

A teacher grading one exam at a time vs a grading machine that stamps a whole row of identical exams at once. The machine is fast only if the exams are lined up (contiguous, aligned data) and need the same operation (no branches).

```
 AVX2 FMA on 8 floats:  ymm0 = ymm1 * ymm2 + ymm0
   ymm1: [a0 a1 a2 a3 a4 a5 a6 a7]
   ymm2: [b0 b1 b2 b3 b4 b5 b6 b7]
   ymm0: [c0+a0b0 … c7+a7b7]          one instruction, 16 FLOPs
```

**Where the analogy breaks:** vector units can also handle some irregular cases (masks, gathers, shuffles), at a cost.

## Core concepts

### 1. Vector widths and ISAs
x86: SSE (128-bit), AVX/AVX2 (256-bit), AVX-512 (512-bit), AMX (tile matrix unit). Arm: NEON (128-bit), SVE/SVE2 (scalable 128–2048 bits), SME (matrix). RISC-V: RVV (scalable). AIE: wide vector and matrix units with large accumulators.

### 2. Fixed vs scalable vectors
Fixed-width code hard-codes 8 or 16 lanes. **Vector-length agnostic** ISAs (SVE, RVV) let code query the length at runtime, so one binary adapts to hardware width.

### 3. Getting vector code
Auto-vectorisation (compiler), pragmas and hints (`restrict`, alignment, `#pragma omp simd`), portable SIMD libraries (`std::experimental::simd`, Highway, xsimd), intrinsics (`_mm256_fmadd_ps`, `vfmaq_f32`), and matrix APIs.

### 4. Obstacles
Aliasing, loop-carried dependences, non-unit strides (gathers are slow), branches (need masks/blends), mixed types (conversions), and misaligned or remainder elements (masked tails).

### 5. Peak math
FLOPs/cycle per core = FMA units × lanes × 2. AVX-512 with two FMA units: 2 × 16 × 2 = 64 FP32 FLOPs/cycle; at 3 GHz, 192 GFLOP/s per core. Achieving it requires register blocking ([micro-kernels](../15-kernels-hpc/03-vectorization-and-registers.md)).

### Running example
The lab's tiled GEMM inner loop `C[i][j] += a * B[k][j]` over j is unit-stride and independent: with `-O3 -march=native`, the compiler vectorises it into FMAs over 8 (AVX2) or 16 (AVX-512) floats. Reading the assembly confirms `vfmadd231ps` on ymm or zmm registers.

### 🔬 P2: Advanced SIMD
Shuffle and permute costs, AVX-512 frequency effects on older Intel parts, predication on SVE, horizontal reductions, mixed-precision dot-product instructions (VNNI, SDOT), and matrix extensions (AMX tiles, SME outer products).

## In my work

Prompts:
- How do AIE vector widths and accumulator precisions compare with AVX-512 for int8 dot products?
- What does a vectorised AIE inner loop need that a CPU loop doesn't (explicit loads into vector registers, accumulator management)?

## Across the industry

| ISA | Width | Matrix extension | int8 dot product |
|---|---|---|---|
| x86 | 128/256/512 | AMX | VNNI |
| Arm | 128 (NEON), scalable (SVE) | SME | SDOT/UDOT, I8MM |
| RISC-V | scalable (RVV) | vendor/extension proposals | extensions |
| AIE-ML | wide vectors | matrix multiply unit | native |

## Gotchas

- **Assuming the compiler vectorised** without checking.
- **Data layouts with stride** (array of structs) blocking vectorisation.
- **Remainder loops** that are slow or wrong.

## Recall
- Q:: FP32 lanes in AVX2 and AVX-512? ;; A:: 8 and 16.
- Q:: What is a gather? ;; A:: A vector load from non-contiguous addresses given by an index vector.
- Q:: What does `restrict` help with? ;; A:: Tells the compiler pointers don't alias, enabling vectorisation.
- Q:: Name ARM's scalable vector extension. ;; A:: SVE (and SME for matrix).
- Q:: What does AMX add to x86? ;; A:: Tile registers and a matrix-multiply unit for int8/bf16.

## You can now…
- [ ] Explain SIMD and the vector ISAs on x86, Arm and RISC-V.
- [ ] Compute peak FLOPs per core from vector width and FMA units.
- [ ] List what blocks vectorisation and how to fix each.
- [ ] Check from assembly whether a loop was vectorised.

## References
- Intel Intrinsics Guide; Arm NEON and SVE programmer's guides.
- Hennessy & Patterson, *Computer Architecture*, chapter 4 (data-level parallelism).
- Google Highway library documentation.
