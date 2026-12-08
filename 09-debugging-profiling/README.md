# Debugging and profiling

Part B — Programming · home of: gdb, sanitizers, profiling method

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [gdb](01-gdb.md) | core | 1w | build flags and optimised code, breakpoints, stepping, print/x/ptype, pretty-printers, watchpoints, threads, catch, commands, TUI and asm, Python, attach, gdbserver, record and rr; lldb command map |
| 02 | [Sanitizers](02-sanitizers.md) | brief | 1w | ASan, UBSan, TSan, MSan, LSan: what each catches, flags, reading reports, cost |
| 03 | [Valgrind](03-valgrind.md) | brief | none | memcheck, callgrind, cachegrind, massif |
| 04 | [perf and profiling](04-perf-and-profiling.md) | core | 1w | perf stat/record/report, flame graphs, hardware counters, top-down analysis, linking counters to the roofline |
| 05 | [Core dumps](05-core-dumps.md) | brief | 4w | enabling, loading in gdb, triage from a backtrace |
| 06 | [Embedded debugging](06-embedded-debugging.md) | brief | none | JTAG/SWD, OpenOCD, hardware breakpoints, HardFault triage |
| 07 | [Debugging compilers](07-compiler-debugging.md) | core | 4w | read after 13 and 14: -print-after-all, -debug-only, opt-bisect-limit, MLIR IR printing flags, mlir-opt and mlir-reduce repros, debugging a crashing pass |
| 08 | [Debugging accelerators](08-accelerator-debugging.md) | core | 4w | read after 11 and 12: AIE simulator and event trace, cuda-gdb, Nsight Systems and Compute, rocgdb, rocprof |
| 09 | [Other tools](09-other-tools.md) | brief | 4w | strace, ltrace, objdump, nm, readelf, ldd, Compiler Explorer |
