---
title: "Core dumps"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Core dumps

> **Prereqs:** [gdb](01-gdb.md) · **Home of:** core dumps · **Used by:** [runbook: miscompile](../16-production-engineering/06-runbook-miscompile.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A core dump is a snapshot of a crashed process's memory and registers, for debugging after the fact.
- Enable them with `ulimit -c unlimited`; `/proc/sys/kernel/core_pattern` (or systemd-coredump with `coredumpctl`) decides where they go.
- Load with `gdb ./prog core`; `bt` shows the crash stack; inspect variables and threads as usual.
- Keep the exact binary and debug symbols for each release so dumps can be read.
- Common causes: null or dangling pointers, stack overflow, aborts from assertions or std::terminate.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *A service crashed overnight. How do you debug it?* — Get the core dump (coredumpctl or core_pattern path), load it in gdb with the matching binary and symbols, run bt and thread apply all bt, then inspect state.
2. *Why keep debug symbols for releases?* — Without matching symbols, the dump's stacks and variables can't be mapped to source.
3. *What does SIGABRT in a dump usually mean?* — An assertion failure, std::terminate, or detected heap corruption.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Crashes in CI, at a customer or after hours of running can't be reproduced under a debugger easily. A core dump captures the crashed process so you can debug it later, exactly as it was.

## Mental model
A core is a photo of the process at the moment of death: memory segments + registers of every thread. gdb plus the **exact** binary and its debug symbols turns the photo back into stacks and variables. No execution: you can't step or call functions.

## Core concepts
- **Enable**: `ulimit -c unlimited` (per shell); services via systemd `LimitCORE=infinity`.
- **Where**: `/proc/sys/kernel/core_pattern`: a file pattern (`core.%e.%p`) or a pipe to a handler (`|/usr/lib/systemd/systemd-coredump …`, apport on Ubuntu).
- **systemd-coredump**: `coredumpctl list`, `coredumpctl info PID`, `coredumpctl gdb PID`, `coredumpctl dump PID -o core`.
- **Load**: `gdb ./app core` → `bt` (crash stack), `bt full` (with locals), `info threads`, `thread apply all bt`, `frame N`, `info registers`, `x/16gx $sp`, `p *obj`.
- **Signals**: SIGSEGV (bad memory access), SIGABRT (`abort`, failed `assert`, `std::terminate`, glibc heap corruption checks), SIGFPE (integer divide by zero), SIGBUS (misaligned or truncated mmap), SIGILL (bad instruction, e.g. `-march` mismatch).
- **Symbols**: ship stripped binaries, keep debug info (separate `.debug` files, build-id, debuginfod) per release.
- **Triage**: read the top frames for your code; check the faulting address (`0x0`–small → null deref; huge/odd → garbage pointer); look at `$_siginfo`; then reproduce with sanitizers.
- **Live alternatives**: `gcore PID` dumps a running process without killing it.

## In my work
Compiler crashes in CI (an assertion in an MLIR pass on a customer model) are triaged from the core and the backtrace: the top MLIR frames name the pass and pattern, and the op printed in the assertion message identifies the IR that triggered it, which then becomes a reduced lit test.

## Across the industry
| Platform | Post-mortem format |
|---|---|
| Linux | ELF core, systemd-coredump, debuginfod |
| Windows | minidump / full dump, WinDbg |
| macOS | crash reports, lldb with cores |
| GPU | CUDA core dumps (`CUDA_ENABLE_COREDUMP_ON_EXCEPTION=1`), loaded in cuda-gdb |

## Gotchas
- A core from a different build of the binary gives nonsense stacks; match build IDs.
- Containers often have core dumps disabled or written inside the container's filesystem.
- Stack overflow cores have very deep, repetitive backtraces; look at the bottom for the entry point of the recursion.

## Recall
- Q:: Enable core dumps in a shell? ;; A:: ulimit -c unlimited.
- Q:: List systemd core dumps? ;; A:: coredumpctl list.
- Q:: Open a core in gdb? ;; A:: gdb ./prog core.
- Q:: Where is the core location configured? ;; A:: /proc/sys/kernel/core_pattern.
- Q:: What does a dump contain? ;; A:: The process's memory and register state at the crash.

## You can now…
- [ ] Enable, find and load a core dump
- [ ] Triage a crash from signal, faulting address and backtrace
- [ ] Set up symbol management so release cores are readable

## References
- man core(5)
- systemd-coredump and coredumpctl documentation
- GDB manual: Debugging with core files
- NVIDIA cuda-gdb documentation: GPU core dumps
