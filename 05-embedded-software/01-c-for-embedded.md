---
title: "C for embedded"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# C for embedded

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** volatile, restrict, alignment, endianness, packing, bitfields, integer promotion traps

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `volatile` tells the compiler every access matters (MMIO registers, variables changed by ISRs); it does **not** make code thread-safe or atomic.
- `restrict` promises no aliasing, enabling optimisation.
- Alignment and **packing**: packed structs match wire formats but cause slow or faulting unaligned access.
- **Endianness**: byte order differs between systems and protocols; convert explicitly (htonl, builtin byte swaps).
- Traps: integer promotion (uint8 + uint8 is int), signed/unsigned comparison, bitfield layout is implementation-defined, shifts of signed values.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When must a variable be volatile?* — When it's a hardware register or changed outside normal flow (ISR, DMA) and every read or write must really happen.
2. *Does volatile make a variable safe between threads?* — No: it gives no atomicity or ordering between threads; use atomics or proper synchronisation.
3. *Why avoid bitfields for register maps?* — Their layout, ordering and access width are implementation-defined, so use masks and shifts.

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
- Q:: What does restrict promise? ;; A:: The pointer is the only way to access that object in its scope.
- Q:: Little vs big endian? ;; A:: Little-endian stores the least significant byte first; big-endian the most significant.
- Q:: What is integer promotion? ;; A:: Small integer types are converted to int before arithmetic.
- Q:: Why can packed structs be slow? ;; A:: Members may be unaligned, needing multiple accesses or faulting on some CPUs.
- Q:: Safe way to read a 32-bit big-endian value from a byte buffer? ;; A:: Assemble it with shifts from individual bytes (or memcpy then byte-swap).

## You can now…
- [ ] TODO

## References
TODO
