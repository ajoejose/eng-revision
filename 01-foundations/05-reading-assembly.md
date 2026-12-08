---
title: "Reading assembly"
tier: brief
crash: 4w
roles: [compiler, kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Reading assembly

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** x86-64 and AArch64 registers and common instructions, calling conventions, stack frames, reading compiler output in Compiler Explorer

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Read compiler output to see what your code really does: vectorised or not, spills, branches, calls.
- x86-64: 16 general registers (rax…r15), SIMD registers xmm/ymm/zmm; AArch64: x0–x30 (w for 32-bit), vector v0–v31.
- Calling convention: System V x86-64 passes the first integer args in rdi, rsi, rdx, rcx, r8, r9 and returns in rax; AArch64 uses x0–x7 and returns in x0.
- Signs of good code in hot loops: vector instructions (vfmadd, fmla), few loads/stores per FLOP, no calls, few branches.
- Use Compiler Explorer (godbolt) or `objdump -d` / `-S` with `-O2`; read the inner loop first.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How can you tell a loop was vectorised on x86?* — Packed instructions on ymm/zmm registers (e.g. vfmadd231ps, vmovups) and a loop step larger than one element.
2. *Which registers hold the first two integer arguments on x86-64 Linux?* — rdi and rsi.
3. *What is a register spill?* — When values don't fit in registers, the compiler stores them to the stack and reloads them, adding memory traffic in hot loops.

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
- Q:: Where is the return value on x86-64 and AArch64? ;; A:: rax and x0.
- Q:: What does `ps` vs `pd` mean in x86 SIMD mnemonics? ;; A:: Packed single-precision vs packed double-precision.
- Q:: What does an FMA instruction compute? ;; A:: a × b + c with one rounding.
- Q:: Tool to view assembly interleaved with source? ;; A:: objdump -d -S on a binary built with -g, or Compiler Explorer.
- Q:: Callee-saved register meaning? ;; A:: A register a function must restore before returning if it uses it.
- Q:: Why read -O2 output rather than -O0? ;; A:: -O0 keeps everything in memory and isn't representative of real performance.

## You can now…
- [ ] TODO

## References
TODO
