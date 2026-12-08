---
title: "Instruction set architectures"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Instruction set architectures

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** RISC vs CISC, x86-64, AArch64, RISC-V, what an ISA promises

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- An **ISA** is the contract between software and hardware: instructions, registers, memory model and encoding. Implementations vary underneath.
- **RISC** (ARM, RISC-V): fixed-length, load/store, simple instructions. **CISC** (x86): variable-length, memory operands; modern x86 decodes into RISC-like micro-ops.
- Main ISAs: **x86-64** (desktops, servers), **AArch64** (phones, Apple, cloud), **RISC-V** (open, extensible, popular for accelerators' control cores).
- ISAs also define vector extensions (AVX, SVE, RVV) and the memory ordering model.
- Accelerators often have their own ISAs (e.g. VLIW for AIE) that only the compiler targets.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *RISC vs CISC today?* — The distinction is mostly in encoding and decode: x86 translates complex instructions into micro-ops, so both run RISC-like pipelines internally.
2. *Why is RISC-V popular for accelerators?* — It's open and royalty-free, small, and allows custom extensions for control cores and domain-specific instructions.
3. *What does an ISA not specify?* — Microarchitecture: pipeline depth, cache sizes, out-of-order width, latencies.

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
- Q:: Define ISA. ;; A:: The instruction set architecture: the programmer-visible interface of a processor.
- Q:: What is a load/store architecture? ;; A:: Only load and store instructions access memory; arithmetic works on registers.
- Q:: What are micro-ops? ;; A:: Internal simpler operations that x86 decoders translate instructions into.
- Q:: Name x86, ARM and RISC-V vector extensions. ;; A:: AVX/AVX-512, NEON/SVE, RVV.
- Q:: ISA vs microarchitecture? ;; A:: ISA is the contract; microarchitecture is one implementation of it.

## You can now…
- [ ] TODO

## References
TODO
