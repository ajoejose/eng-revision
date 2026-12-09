---
title: "Reading assembly"
tier: brief
crash: 4w
roles: [compiler, kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Reading assembly

> **Prereqs:** [compile and link](04-compile-and-link.md), [ISA](../02-computer-architecture/01-isa.md) · **Home of:** reading assembly · **Used by:** [gdb](../09-debugging-profiling/01-gdb.md), [vectorisation](../13-compilers/10-vectorization.md), [vectorisation and registers](../15-kernels-hpc/03-vectorization-and-registers.md)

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
The compiler's output is the truth about performance: whether a loop vectorised, whether values spilled to the stack, whether a call was inlined. Compiler and kernel engineers read assembly daily; you don't need to write it, but you need to skim it fast.

## Mental model
Find the hot loop (a backward jump), then ask four questions: **vector or scalar? how many loads/stores per FLOP? any calls? any spills (stack accesses)?**
```cpp
void axpy(float a, const float* x, float* y, int n) { for (int i = 0; i < n; ++i) y[i] += a * x[i]; }
```
```asm
.L3:                                  ; x86-64, -O3 -mavx2 -mfma, inner loop
  vmovups  ymm1, [rdi+rax]            ; load 8 floats of x
  vfmadd213ps ymm1, ymm0, [rsi+rax]   ; ymm1 = a*x + y (8 lanes, fused)
  vmovups  [rsi+rax], ymm1            ; store 8 floats of y
  add      rax, 32
  cmp      rax, rdx
  jne      .L3                        ; backward jump = loop
```

## Core concepts
**x86-64 (Intel syntax shown; AT&T reverses operands and uses %reg)**
- Registers: rax, rbx, rcx, rdx, rsi, rdi, rbp, rsp, r8–r15 (eax etc. = low 32 bits); xmm (128), ymm (256), zmm (512).
- System V calls: args in rdi, rsi, rdx, rcx, r8, r9 (floats in xmm0–7); return rax/xmm0; callee-saved rbx, rbp, r12–r15; 16-byte stack alignment at calls.
- Mnemonics: `mov`, `lea` (address arithmetic, often used for math), `add/sub/imul`, `cmp/test` + `jcc`, `call/ret`, `push/pop`; SIMD suffixes `ps`/`pd` (packed single/double), `ss`/`sd` (scalar).

**AArch64**
- x0–x30 (w0–w30 for 32-bit), sp, x29 frame pointer, x30 link register; v0–v31 vectors (q/d/s views), SVE z registers.
- AAPCS64: args x0–x7 / v0–v7; return x0 / v0; callee-saved x19–x28, v8–v15 (low 64 bits).
- Mnemonics: `ldr/str`, `ldp/stp` (pairs), `add`, `madd`, `cmp` + `b.ne`, `bl` (call), `ret`; NEON `fmla v0.4s, v1.4s, v2.4s`.

**Stack frames**: prologue saves frame pointer/callee-saved regs and adjusts sp; locals at negative offsets from rbp/x29 (or sp-relative). Lots of `[rsp+…]` traffic in a hot loop = spills.

**Tools**: Compiler Explorer (compare flags/compilers), `objdump -d -C -M intel`, `-S` with `-g` to interleave source, `perf annotate` to see hot instructions, `llvm-mca` to estimate throughput of a block.

## In my work
AIE kernel tuning reads the VLIW bundle listing from the AIE compiler: each line holds several slots (vector MAC, two loads, a store, moves). The questions are the same: is the MAC slot busy every cycle in the inner loop, are there stalls (`nop` bundles), are values spilling to the stack?

## Across the industry
| Target | Assembly to read |
|---|---|
| x86-64 / AArch64 | objdump, godbolt |
| NVIDIA | PTX (virtual) and SASS (`cuobjdump -sass`, Nsight Compute source view) |
| AMD GPU | AMDGCN ISA (`--save-temps`, llvm-objdump) |
| AIE | AIE compiler listings / llvm-aie objdump |

## Gotchas
- AT&T vs Intel syntax reverse operand order; check which you're reading.
- `-O0` output is misleading for performance (everything goes through the stack).
- A vectorised main loop can still run scalar remainder or fallback code; check which path executes.

## Recall
- Q:: Where is the return value on x86-64 and AArch64? ;; A:: rax and x0.
- Q:: What does `ps` vs `pd` mean in x86 SIMD mnemonics? ;; A:: Packed single-precision vs packed double-precision.
- Q:: What does an FMA instruction compute? ;; A:: a × b + c with one rounding.
- Q:: Tool to view assembly interleaved with source? ;; A:: objdump -d -S on a binary built with -g, or Compiler Explorer.
- Q:: Callee-saved register meaning? ;; A:: A register a function must restore before returning if it uses it.
- Q:: Why read -O2 output rather than -O0? ;; A:: -O0 keeps everything in memory and isn't representative of real performance.

## You can now…
- [ ] Find a hot loop and say whether it's vectorised, spilling or calling
- [ ] Name x86-64 System V and AArch64 argument and return registers
- [ ] Use Compiler Explorer, objdump and perf annotate together

## References
- System V AMD64 ABI
- Arm Procedure Call Standard for AArch64 (AAPCS64)
- Compiler Explorer (godbolt.org)
- Matt Godbolt, What Has My Compiler Done for Me Lately? (CppCon 2017)
