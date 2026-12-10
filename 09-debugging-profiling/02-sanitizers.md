---
title: "Sanitizers"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Sanitizers

> **Prereqs:** [gdb](01-gdb.md), [UB and performance](../06-cpp/14-undefined-behaviour-and-performance.md) · **Home of:** sanitizers · **Used by:** [valgrind](03-valgrind.md), [accelerator debugging](08-accelerator-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **ASan** (`-fsanitize=address`): out-of-bounds, use-after-free, double free, leaks (via LSan); ~2× slowdown.
- **UBSan** (`-fsanitize=undefined`): signed overflow, invalid shifts, misaligned access, null dereference and more; low overhead.
- **TSan** (`-fsanitize=thread`): data races; 5–15× slowdown; can't combine with ASan.
- **MSan** (Clang only): reads of uninitialised memory; needs all code instrumented.
- Run tests under sanitizers in CI; read the report's first error and its allocation/free stacks.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Which sanitizer finds a data race?* — ThreadSanitizer (TSan).
2. *How do you read an ASan use-after-free report?* — It shows the bad access stack, then where the memory was freed and where it was allocated; fix the lifetime issue those stacks reveal.
3. *Why can't you use ASan and TSan together?* — They instrument memory differently and conflict; run separate builds.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Memory errors and UB often don't crash where they happen; they corrupt something that fails later. Sanitizers make the compiler add checks so the program stops at the first bad access, with a stack trace.

## Mental model
**ASan** keeps **shadow memory**: one shadow byte per 8 application bytes says how many are addressable. Allocations get **red zones** around them; freed memory is **quarantined**. Every load/store checks the shadow first.
```
[redzone][ 32-byte object ][redzone]   access into redzone → report
freed block → quarantine → access → heap-use-after-free report
```

## Core concepts
| Sanitizer | Flag | Catches | Cost |
|---|---|---|---|
| ASan | `-fsanitize=address` | heap/stack/global overflow, use-after-free, double free, use-after-return (opt-in) | ~2× time, ~3× memory |
| LSan | in ASan, or `-fsanitize=leak` | leaks at exit | small |
| UBSan | `-fsanitize=undefined` | signed overflow, bad shifts, misaligned/null access, bad casts, out-of-range enum/bool | low |
| TSan | `-fsanitize=thread` | data races, some deadlocks | 5–15× time, 5–10× memory |
| MSan | `-fsanitize=memory` (Clang) | uninitialised reads | ~3×; needs everything instrumented |

**Typical build:**
```bash
clang++ -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined app.cpp
ASAN_OPTIONS=detect_leaks=1:abort_on_error=1 UBSAN_OPTIONS=print_stacktrace=1 ./a.out
```
- `-fno-sanitize-recover=undefined` makes UBSan stop at the first error (good in CI).
- **Reading an ASan report**: the error type and the bad access stack first; then "freed by thread … here" and "previously allocated by … here". The bug is a lifetime mismatch between those stacks.
- ASan and TSan (and MSan) can't be combined; build separate CI variants.
- Use `__attribute__((no_sanitize("address")))` sparingly for intentional tricks.

## In my work
Compiler passes are big C++ programs that mutate graphs: use-after-free when an op is erased while still referenced is a classic, and ASan finds it on the first run. Host runtimes that hand buffers to the NPU benefit from ASan for host-side lifetimes; device memory needs device-level tools ([accelerator debugging](08-accelerator-debugging.md)). LLVM and MLIR run their test suites under sanitizer bots for this reason.

## Across the industry
| Platform | Tool |
|---|---|
| CPU (GCC/Clang/MSVC) | ASan, UBSan, TSan (MSVC has ASan) |
| NVIDIA GPU | compute-sanitizer (memcheck, racecheck, initcheck, synccheck) |
| AMD GPU | ROCm AddressSanitizer for HIP (needs `xnack+`) |
| Rust | safe by default; sanitizers for `unsafe` and FFI |

## Gotchas
- Sanitizers only find bugs on paths your tests execute; combine with fuzzing.
- Linking uninstrumented libraries hides bugs inside them (and breaks MSan).
- `-O1` keeps reports readable and runs fast; `-O0` is slow, `-O2` may inline away frames.
- A clean ASan run doesn't prove no races; run TSan too.

## Recall
- Q:: Flags for ASan and UBSan together? ;; A:: -fsanitize=address,undefined -g -fno-omit-frame-pointer.
- Q:: What does LSan detect? ;; A:: Memory leaks.
- Q:: Overhead of ASan? ;; A:: About 2× time and more memory.
- Q:: Which compiler offers MSan? ;; A:: Clang.
- Q:: Make UBSan abort on error? ;; A:: -fno-sanitize-recover=undefined.

## You can now…
- [ ] Pick the right sanitizer for a crash, a race or a wrong value
- [ ] Build and run with ASan + UBSan and read a use-after-free report
- [ ] Explain shadow memory, red zones and quarantine

## References
- Clang documentation: AddressSanitizer, UndefinedBehaviorSanitizer, ThreadSanitizer, MemorySanitizer
- Serebryany et al., AddressSanitizer: A Fast Address Sanity Checker (USENIX ATC 2012)
- ROCm documentation: Using the AddressSanitizer on a GPU
- NVIDIA compute-sanitizer documentation
