---
title: "Valgrind"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Valgrind

> **Prereqs:** [gdb](01-gdb.md), [sanitizers](02-sanitizers.md) · **Home of:** Valgrind tools · **Used by:** [perf and profiling](04-perf-and-profiling.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Valgrind runs programs on a synthetic CPU, so it needs no recompilation but is slow (10–50×).
- **memcheck**: invalid reads and writes, uninitialised use, leaks.
- **callgrind**: instruction-level call-graph profiling (view with KCachegrind).
- **cachegrind**: simulated cache and branch behaviour per line.
- **massif**: heap usage over time. Sanitizers are faster for most memory bugs today.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Valgrind memcheck vs ASan?* — memcheck needs no rebuild but is far slower; ASan needs recompilation, runs much faster and catches stack and global overflows better.
2. *What does massif show?* — Heap memory usage over time and which call sites allocate it.
3. *When is callgrind useful?* — Deterministic, instruction-count call graphs to find hot functions without sampling noise.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Valgrind instruments unmodified binaries, including third-party libraries you can't rebuild with sanitizers. Its cache and call-graph simulators also give exact, deterministic counts that sampling profilers can't.

## Mental model
Valgrind is a JIT: it translates every instruction of your program into instrumented code running on a synthetic CPU. Nothing escapes it, and everything is 10–50× slower.
```
your binary ─▶ Valgrind core (disassemble → IR → instrument → recompile) ─▶ tool: memcheck | callgrind | cachegrind | massif | helgrind
```

## Core concepts
- **memcheck** (default): invalid reads/writes, use of uninitialised values (tracks definedness bit by bit), invalid/double frees, mismatched `new`/`free`, leaks.
```bash
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./app
```
  `--track-origins=yes` shows where uninitialised values came from (slower).
- **Leak kinds**: definitely lost (no pointer left: real leak), indirectly lost (reachable only from lost blocks), possibly lost (interior pointers), still reachable (pointers exist at exit: often fine).
- **callgrind**: exact instruction counts per function and call graph; `callgrind_annotate`, **KCachegrind** GUI; can toggle collection around a region.
- **cachegrind**: simulated I1/D1/LL cache misses and branch mispredicts per line (`cg_annotate`); deterministic, good for comparing code versions; the simulated cache may differ from real hardware.
- **massif**: heap usage snapshots over time (`ms_print`, massif-visualizer); finds peak memory and who allocated it.
- **helgrind / DRD**: data race detection (TSan is usually faster and better).
- **Suppressions** (`--suppressions=file`) silence known issues in third-party libraries; `--gen-suppressions=all` writes them.

## In my work
Valgrind is handy for host-side code linked against prebuilt vendor libraries (runtime, drivers' user-space libraries) where an ASan build isn't possible, and massif helps size host memory use of compilers on large models. It can't see device memory and may not support every new instruction set extension.

## Across the industry
| Need | Prefer |
|---|---|
| Memory errors in your own code | ASan/UBSan (much faster) |
| Uninitialised reads in prebuilt binaries | memcheck |
| Deterministic instruction/cache counts | callgrind/cachegrind |
| Heap profiling | massif, heaptrack, jemalloc profiling |
| Races | TSan |

## Gotchas
- Very slow: use small inputs.
- Custom allocators hide errors from memcheck unless annotated (client requests).
- Code using unsupported instructions (e.g. some AVX-512 or newer extensions) can crash under Valgrind.

## Recall
- Q:: Run memcheck with leak details? ;; A:: valgrind --leak-check=full ./prog.
- Q:: Tool to view callgrind output? ;; A:: KCachegrind.
- Q:: Why is Valgrind slow? ;; A:: It translates and instruments every instruction at runtime.
- Q:: What does cachegrind simulate? ;; A:: Cache and branch-predictor behaviour.
- Q:: Need to recompile for Valgrind? ;; A:: No, though -g helps.

## You can now…
- [ ] Run memcheck with leak and origin tracking and classify leak kinds
- [ ] Profile with callgrind and read the result in KCachegrind
- [ ] Choose Valgrind vs sanitizers for a given bug

## References
- Valgrind user manual (valgrind.org)
- Nethercote and Seward, Valgrind: A Framework for Heavyweight Dynamic Binary Instrumentation (PLDI 2007)
