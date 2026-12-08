---
title: "Bit manipulation"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Bit manipulation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** masks, popcount, power of two, XOR tricks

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
- Q:: Clear the lowest set bit? ;; A:: x & (x − 1).
- Q:: Isolate the lowest set bit? ;; A:: x & −x.
- Q:: Check bit k? ;; A:: (x >> k) & 1.
- Q:: Set bit k? ;; A:: x | (1 << k).
- Q:: Is 1 << 32 safe for a 32-bit int? ;; A:: No, shifting by ≥ the width is undefined.

## You can now…
- [ ] TODO

## References
TODO
