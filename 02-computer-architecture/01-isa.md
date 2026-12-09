---
title: "Instruction set architectures"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Instruction set architectures

> **Prereqs:** [number systems](../01-foundations/01-number-systems.md), [digital logic](../01-foundations/02-digital-logic.md) · **Home of:** instruction set architectures · **Used by:** [pipelining](02-pipelining.md), [reading assembly](../01-foundations/05-reading-assembly.md), [instruction selection](../13-compilers/11-instruction-selection.md)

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
Software must run on many chips across many years. The ISA is the stable contract (instructions, registers, memory semantics) that lets compilers target "x86-64" or "AArch64" while each generation's hardware changes underneath.

## Mental model
```
software: compilers, OS, apps
──────────── ISA (contract) ────────────   registers, instructions, encodings, memory model, privilege levels
hardware: microarchitecture (pipeline depth, caches, OoO width) — varies per chip
```

## Core concepts
- **What an ISA defines**: register file, instruction semantics and encodings, addressing modes, data types, memory ordering model, exceptions/privilege levels, extensions discovery (CPUID, ID registers, misa).
- **RISC vs CISC**: RISC = fixed-length encoding, load/store, many registers, simple ops (Arm, RISC-V, MIPS). CISC = variable length (x86: 1–15 bytes), memory operands, complex instructions. Modern x86 decodes to RISC-like micro-ops, so the distinction is mostly about decode cost and encoding density today.
- **x86-64**: 16 GPRs, SSE/AVX/AVX-512 (16 or 32 vector regs), AMX tiles; strong memory model (TSO).
- **AArch64**: 31 GPRs, NEON (128-bit), SVE/SVE2 (vector-length agnostic, 128–2048 bits), SME (matrix); weak memory model with explicit barriers and acquire/release instructions.
- **RISC-V**: small base (RV32I/RV64I) + extensions (M, A, F, D, C, V for vectors); open and customisable, popular for accelerator control cores (Tenstorrent, many NPUs' controllers).
- **VLIW**: the compiler packs independent operations into one long instruction word; hardware doesn't schedule (AIE cores, many DSPs, older Itanium). Puts scheduling burden on the compiler.
- **Accelerator ISAs**: PTX (virtual, NVIDIA) → SASS (real, undocumented); AMDGCN (documented); AIE VLIW ISA (via AMD's compilers).

## In my work
AIE cores are VLIW SIMD processors: each instruction bundle can issue vector MAC, loads, stores, moves and scalar ops in parallel slots. Performance depends on the compiler filling the slots (software pipelining, initiation interval), which is why AIE kernel tuning looks at the generated bundle schedule, not just the source.

## Across the industry
| ISA | Where | Notable |
|---|---|---|
| x86-64 | PCs, servers | AVX-512, AMX; TSO memory model |
| AArch64 | phones, Apple, Graviton/Grace/Cobalt | SVE2, SME; weak ordering |
| RISC-V | MCUs, accelerators' control cores | modular, open |
| PTX / AMDGCN | GPUs | SIMT ISAs |
| AIE (VLIW) | Versal, XDNA | wide vector + MAC slots |

## Gotchas
- Binaries built for newer extensions crash (SIGILL) on older CPUs of the "same" ISA.
- Memory-model differences (x86 TSO vs Arm weak) expose concurrency bugs when porting.
- "RISC is faster" is not true by itself: microarchitecture dominates.

## Recall
- Q:: Define ISA. ;; A:: The instruction set architecture: the programmer-visible interface of a processor.
- Q:: What is a load/store architecture? ;; A:: Only load and store instructions access memory; arithmetic works on registers.
- Q:: What are micro-ops? ;; A:: Internal simpler operations that x86 decoders translate instructions into.
- Q:: Name x86, ARM and RISC-V vector extensions. ;; A:: AVX/AVX-512, NEON/SVE, RVV.
- Q:: ISA vs microarchitecture? ;; A:: ISA is the contract; microarchitecture is one implementation of it.

## You can now…
- [ ] Explain what an ISA promises vs what microarchitecture decides
- [ ] Compare x86-64, AArch64 and RISC-V on registers, vectors and memory model
- [ ] Explain VLIW and why it shifts work to the compiler

## References
- Hennessy and Patterson, *Computer Architecture*, appendix A
- Arm Architecture Reference Manual (A-profile)
- RISC-V unprivileged ISA specification
- Intel 64 and IA-32 Architectures Software Developer's Manual, Vol. 1
