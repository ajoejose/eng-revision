---
title: "Number systems"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Number systems

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** binary, hex, two's complement, overflow, bit operations, fixed-point notation (Qm.n)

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
- Q:: Range of an n-bit two's complement integer? ;; A:: −2ⁿ⁻¹ to 2ⁿ⁻¹ − 1.
- Q:: How many bits per hex digit? ;; A:: Four.
- Q:: Check if x is a power of two with bit ops? ;; A:: x != 0 && (x & (x − 1)) == 0.
- Q:: Arithmetic vs logical right shift? ;; A:: Arithmetic copies the sign bit in (signed division by 2, rounding toward −∞); logical shifts in zeros.
- Q:: What does saturation mean in fixed point? ;; A:: Clamp results to the representable min/max instead of wrapping on overflow.
- Q:: Is unsigned overflow undefined in C++? ;; A:: No, it wraps modulo 2ⁿ; signed overflow is undefined.

## You can now…
- [ ] TODO

## References
TODO
