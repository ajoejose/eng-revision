---
title: "Number systems"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Number systems

> **Prereqs:** none · **Home of:** binary, two's complement and fixed point · **Used by:** [numerics](08-numerics.md), [bit manipulation](../07-dsa/13-bit-manipulation.md), [DSP and fixed point](../04-embedded-architecture/07-dsp-and-fixed-point.md), [quantisation](../10-dl-fundamentals/07-quantization.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Computers store everything in **binary**; **hex** is shorthand where each digit is 4 bits (0xFF = 255).
- **Two's complement**: negative x is stored as invert-all-bits + 1, so addition works the same for signed and unsigned. An n-bit range is −2ⁿ⁻¹ … 2ⁿ⁻¹−1.
- **Overflow** wraps modulo 2ⁿ in hardware; in C/C++ unsigned wrap is defined, signed overflow is undefined behaviour.
- Bit operations: AND masks, OR sets, XOR toggles, shifts multiply/divide by powers of two (arithmetic right shift keeps the sign).
- **Fixed point Qm.n** stores a real number as an integer scaled by 2ⁿ: cheap arithmetic on DSPs and int8 NPUs, with explicit rounding and saturation.

**Must-know numbers and formulas**
- int8: −128…127 · uint8: 0…255 · int16: ±32767 · int32: ±2.1×10⁹.
- Q1.15 value = integer ÷ 2¹⁵; product of two Q1.15 is Q2.30, shift right 15 to get back.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How is −5 stored in 8-bit two's complement?* — 5 = 00000101 → invert 11111010 → +1 = 11111011 (0xFB).
2. *Why do CPUs use two's complement?* — One adder handles signed and unsigned, there's a single zero, and subtraction is addition of the negation.
3. *How do you multiply two Q1.15 numbers?* — Multiply as integers into 32 bits (Q2.30), round, shift right by 15, then saturate to the 16-bit range.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Every quantised kernel, register field and overflow bug depends on how integers are stored. int8 NPUs are fixed-point machines; reading their numbers, scales and saturation behaviour requires this page.

## Mental model
An n-bit pattern means nothing until you choose an interpretation:
```
bits 1111 1111:  unsigned 255  |  two's complement −1  |  Q0.7 (signed) −1/128
bits 1000 0000:  unsigned 128  |  two's complement −128 (most negative int8)
```

## Core concepts
- **Binary and hex**: each hex digit = 4 bits; `0x7F = 127`, `0x80 = 128`, `0xFF = 255`, `0x7FFFFFFF = 2³¹ − 1`.
- **Two's complement**: −x = ~x + 1. Range for n bits: −2ⁿ⁻¹ … 2ⁿ⁻¹ − 1. Addition/subtraction hardware is the same for signed and unsigned; only comparisons, division, widening and right shifts differ.
- **Sign extension vs zero extension** when widening: int8 0xFF → int32 0xFFFFFFFF (−1); uint8 0xFF → 0x000000FF (255).
- **Overflow**: hardware wraps mod 2ⁿ. C/C++: unsigned wraps (defined); signed overflow is UB (compilers assume it never happens). DSP/NPU arithmetic often **saturates** instead.
- **Shifts**: left shift = ×2ᵏ (if no overflow); arithmetic right shift = floor division by 2ᵏ for signed (rounds toward −∞: −3 >> 1 = −2); logical right shift fills zeros.
- **Fixed point Qm.n**: integer q represents q / 2ⁿ, with m integer bits (sign included or not, depending on convention).
  - Q1.15 (int16): range [−1, 1 − 2⁻¹⁵], step 2⁻¹⁵ ≈ 3.05e−5.
  - Multiply: Qa.b × Qc.d = Q(a+c).(b+d); Q1.15 × Q1.15 → Q2.30 in 32 bits, then shift right 15 (with rounding: add 2¹⁴ first) and saturate to Q1.15.
  - Add: align binary points first.
- **Rounding**: truncation (toward −∞ with arithmetic shift), round half up (add half before shift), round half to even (unbiased, used in FP and some NPUs).
- **Saturation**: clamp to [min, max] instead of wrapping; essential for audio, images and quantised activations.

## In my work
INT8 quantised inference is fixed-point arithmetic with a per-tensor or per-channel scale: int8 × int8 products accumulate in int32 (or wider AIE accumulators), then a shift-round-saturate (SRS) step brings results back to int8. Choosing shifts and checking that accumulators can't overflow for the K dimension is everyday NPU work.

## Across the industry
| Format | Use |
|---|---|
| int8 / uint8 | quantised activations and weights |
| int4 | weight-only LLM quantisation |
| Q15 / Q31 | DSP audio, CMSIS-DSP |
| int32 accumulators | GEMM accumulation for int8 |

## Gotchas
- `abs(INT_MIN)` overflows (no positive counterpart).
- Mixing signed and unsigned in comparisons converts the signed operand.
- int8 × int8 sums over large K can exceed int16; use 32-bit accumulators (worst case (−128)² per product: K × 2¹⁴ < 2³¹ requires K ≤ 131,072).

## Recall
- Q:: Range of an n-bit two's complement integer? ;; A:: −2ⁿ⁻¹ to 2ⁿ⁻¹ − 1.
- Q:: How many bits per hex digit? ;; A:: Four.
- Q:: Check if x is a power of two with bit ops? ;; A:: x != 0 && (x & (x − 1)) == 0.
- Q:: Arithmetic vs logical right shift? ;; A:: Arithmetic copies the sign bit in (signed division by 2, rounding toward −∞); logical shifts in zeros.
- Q:: What does saturation mean in fixed point? ;; A:: Clamp results to the representable min/max instead of wrapping on overflow.
- Q:: Is unsigned overflow undefined in C++? ;; A:: No, it wraps modulo 2ⁿ; signed overflow is undefined.

## You can now…
- [ ] Convert between binary, hex, signed and unsigned interpretations
- [ ] Multiply and requantise Q1.15 values with rounding and saturation
- [ ] Explain overflow behaviour in hardware vs C/C++

## References
- Patterson and Hennessy, *Computer Organization and Design*, chapter 2–3
- Henry S. Warren, *Hacker's Delight*, chapter 2
- Arm CMSIS-DSP documentation: fixed-point types
