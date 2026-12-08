---
title: "Undefined behaviour and performance"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Undefined behaviour and performance

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** UB catalogue, strict aliasing, signed overflow, lifetime, what optimisers assume

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Undefined behaviour (UB)** means the standard places no requirements on the program: it may crash, work, or do something surprising after optimisation.
- Optimisers **assume UB never happens** and use that to simplify code (e.g. `i + 1 > i` is always true for signed `i`).
- Common UB: signed overflow, out-of-bounds access, null dereference, use-after-free and other lifetime errors, reading uninitialised values, strict-aliasing violations, data races, shifting by ≥ bit width.
- Type-pun legally with `std::memcpy` or C++20 `std::bit_cast`, not by casting pointers between unrelated types.
- Find UB with UBSan and ASan, `-Wall -Wextra`, and constexpr evaluation (UB is a compile error in constant expressions).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is signed overflow UB, and how does the compiler use it?* — It lets the compiler assume `i + 1 > i`, widen 32-bit loop counters to 64-bit, and compute trip counts. That enables vectorisation and removes checks. `-fwrapv` makes it defined but can cost performance.
2. *What is strict aliasing?* — The compiler may assume pointers to different, unrelated types don't point to the same object (char, unsigned char and std::byte excepted). Violating it lets loads and stores be reordered or cached wrongly.
3. *The program works in debug but fails at -O2. What do you suspect?* — UB that the optimiser is exploiting: uninitialised variables, overflow, aliasing, lifetime or data races. Run UBSan, ASan and TSan.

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
- Q:: What does undefined behaviour mean? ;; A:: The standard imposes no requirements on what the program does, for the whole execution, not just after the UB.
- Q:: Name five common sources of UB. ;; A:: Signed overflow, out-of-bounds access, null dereference, use-after-free, uninitialised reads (also strict aliasing, data races, bad shifts).
- Q:: How do you type-pun a float to its bits legally? ;; A:: `std::bit_cast<uint32_t>(f)` in C++20, or std::memcpy into a uint32_t.
- Q:: Is unsigned overflow UB? ;; A:: No, unsigned arithmetic wraps modulo 2ⁿ; only signed overflow is UB.
- Q:: Which tools catch UB at runtime? ;; A:: UBSan (-fsanitize=undefined), ASan for memory errors, TSan for data races, MSan for uninitialised reads.
- Q:: Why can a null check disappear after a dereference? ;; A:: Dereferencing a null pointer is UB, so after `*p` the compiler may assume p is non-null and delete a later `if (!p)` check.

## You can now…
- [ ] TODO

## References
TODO
