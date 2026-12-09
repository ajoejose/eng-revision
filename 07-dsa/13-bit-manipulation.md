---
title: "Bit manipulation"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Bit manipulation

> **Prereqs:** [number systems](../01-foundations/01-number-systems.md) · **Home of:** bit tricks · **Used by:** [dynamic programming](11-dynamic-programming.md) (bitmask DP), [C for embedded](../05-embedded-software/01-c-for-embedded.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Core tricks: `x & 1` (odd), `x & (x − 1)` clears the lowest set bit, `x & −x` isolates it, `x ^ x = 0`.
- Power of two: `x > 0 && (x & (x − 1)) == 0`. Count bits: `popcount`.
- XOR finds the single non-duplicated number and swaps without temporaries.
- Bitmasks represent subsets of up to ~20 items; iterate subsets of a mask with `s = (s − 1) & mask`.
- Use unsigned types for shifts and be careful with shift counts ≥ the bit width (undefined).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Find the one number that appears once when others appear twice?* — XOR all numbers; pairs cancel.
2. *Count set bits efficiently?* — std::popcount (hardware instruction), or Kernighan's loop x &= x − 1.
3. *Enumerate all subsets of a set of n items?* — Loop mask from 0 to 2ⁿ − 1 and test bits.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Bit operations are single instructions. They give O(1) set operations on small sets, compact flags and masks, and appear constantly in low-level code (register fields, alignment, hashing). Interviewers use them for short puzzles.

## Mental model
Think of an integer as a set of positions: bit k set ⇔ k ∈ S. Then AND = intersection, OR = union, XOR = symmetric difference, `~` = complement.
```
x        = 0b1011000
x - 1    = 0b1010111
x & (x-1)= 0b1010000   lowest set bit cleared
x & -x   = 0b0001000   lowest set bit isolated (two's complement)
```

## Core concepts
- **Single bits**: test `(x >> k) & 1`, set `x | (1u << k)`, clear `x & ~(1u << k)`, toggle `x ^ (1u << k)`.
- **Lowest bit**: clear `x & (x − 1)`; isolate `x & −x`; count trailing zeros `std::countr_zero` / `__builtin_ctz`.
- **Power of two**: `x && !(x & (x − 1))`; next power of two `std::bit_ceil`; log2 `std::bit_width(x) − 1`.
- **Popcount**: `std::popcount`, `__builtin_popcount`; Kernighan loop (`while (x) { x &= x − 1; ++c; }`).
- **Alignment**: round up to multiple of a power of two A: `(x + A − 1) & ~(A − 1)`; check aligned `(x & (A − 1)) == 0`.
- **XOR tricks**: single number among pairs (XOR all); two single numbers (XOR all, split by any set bit); missing number (XOR indices and values).
- **Subsets**: iterate all masks `0..(1<<n)−1`; iterate submasks of `m`: `for (s = m; s; s = (s − 1) & m)`; bitmask DP over subsets (TSP in O(2ⁿ·n²)).
- **Bit fields from registers**: `field = (reg >> SHIFT) & MASK`; write `reg = (reg & ~(MASK << SHIFT)) | (val << SHIFT)`.
- **Gray code**: `g = x ^ (x >> 1)`.

## In my work
Bit fields are everywhere in accelerator programming: DMA buffer-descriptor words, lock and switchbox configuration registers, packet headers in AIE stream switches. Getting shifts and masks right (unsigned types, correct widths) is the difference between a working configuration and a silent hang.

## Across the industry
| Use | Bit technique |
|---|---|
| Allocators, page tables | alignment masks, flags in low bits of pointers |
| Bloom filters, bitsets | popcount, AND/OR over words |
| Chess engines | 64-bit bitboards |
| Hashing / RNG | XOR-shift, rotations |

## Gotchas
- `1 << 31` on a 32-bit signed int is UB in C++ before C++20 and overflow-prone; use `1u` or `1ull`.
- Shift count ≥ width is UB.
- Right shift of negative signed values is arithmetic in practice (defined in C++20), but avoid relying on it in C.
- Python ints are unbounded: `~x` is `−x − 1`; mask with `& 0xFFFFFFFF` to emulate 32-bit.

## Recall
- Q:: Clear the lowest set bit? ;; A:: x & (x − 1).
- Q:: Isolate the lowest set bit? ;; A:: x & −x.
- Q:: Check bit k? ;; A:: (x >> k) & 1.
- Q:: Set bit k? ;; A:: x | (1 << k).
- Q:: Is 1 << 32 safe for a 32-bit int? ;; A:: No, shifting by ≥ the width is undefined.

## You can now…
- [ ] Write the clear/isolate-lowest-bit and power-of-two tests
- [ ] Solve single-number variants with XOR
- [ ] Iterate subsets and submasks, and extract register bit fields

## References
- Henry S. Warren, *Hacker's Delight*
- cppreference: <bit> header
- Sean Anderson, Bit Twiddling Hacks
