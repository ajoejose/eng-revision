---
title: "Undefined behaviour and performance"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Undefined behaviour and performance

> **Prereqs:** [language core](01-language-core.md), [object model](05-object-model-and-abi.md), [scalar optimisations](../13-compilers/07-scalar-optimizations.md) · **Home of:** undefined behaviour · **Used by:** [sanitizers](../09-debugging-profiling/02-sanitizers.md), [miscompile runbook](../16-production-engineering/06-runbook-miscompile.md)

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

C and C++ leave some operations undefined so compilers can generate fast code without runtime checks. The flip side: programs with UB can break in surprising ways, especially after optimisation or a compiler upgrade, and the bug often appears far from its cause. Kernel and compiler engineers must recognise UB, know how optimisers exploit it, and know the legal alternatives. Interviewers love "this works at -O0 but not -O2, why?"

## Mental model

A contract with the compiler: "I promise these things never happen; in return, optimise assuming that." If you break the promise, the compiler isn't wrong; it reasoned from a false premise, and anything can follow.

```cpp
int count_up(int n) {           // signed overflow is UB, so the compiler may assume i + 1 > i
  int c = 0;
  for (int i = 0; i <= n; ++i)  // if n == INT_MAX, this loop overflows i: UB
    ++c;                        // compiler may assume the loop terminates and compute c = n + 1
  return c;
}
int read(int* p) {
  int v = *p;                   // dereference: compiler may now assume p != nullptr
  if (!p) return -1;            // this check can be deleted
  return v;
}
```

**Where the analogy breaks:** UB isn't only about optimisation; some UB (data races, out-of-bounds writes) corrupts state at runtime regardless of flags.

## Core concepts

### 1. Common sources of UB
Signed integer overflow; out-of-bounds access; null, dangling or misaligned pointer dereference; use-after-free and other lifetime errors; reading uninitialised values; **strict aliasing** violations; data races; shifts by negative amounts or ≥ the bit width; modifying a string literal; missing return in a non-void function; infinite loops without side effects (in C++).

### 2. How optimisers use UB
- Signed overflow → loop counters can be widened to 64 bits, trip counts computed, `i + 1 > i` folded: enables vectorisation.
- Strict aliasing → loads through `float*` aren't reloaded after stores through `int*`.
- Null dereference → later null checks removed.
- Lifetime → objects after destruction can be assumed dead.

### 3. Strict aliasing and legal type punning
Accessing an object through a pointer to an unrelated type is UB (char, unsigned char and std::byte excepted). Use `std::memcpy` (optimised to a register move) or `std::bit_cast` (C++20). Unions for punning are allowed in C but not in C++.

### 4. Defined alternatives and flags
Unsigned arithmetic wraps; checked-arithmetic builtins (`__builtin_add_overflow`) detect overflow, and C++26 adds saturating functions (`std::add_sat` and friends); `-fwrapv` makes signed overflow wrap; `-fno-strict-aliasing` disables aliasing assumptions (at a performance cost). Prefer fixing the code.

### 5. Finding UB
UBSan, ASan, TSan, MSan; `-Wall -Wextra`; constexpr evaluation (UB in a constant expression is a compile error); static analysers (clang-tidy).

### Running example
A kernel reinterprets an int8 buffer as int32 for vector loads: `int32_t* p = (int32_t*)bytes;` is a strict-aliasing and possibly alignment violation. Legal versions: `std::memcpy` into an `int32_t`, an aligned buffer allocated as the right type, or vendor intrinsics that load from `void*` with defined behaviour.

### 🔬 P2: Deeper rules
Pointer provenance, `std::launder` and object replacement, implicit-lifetime types and `std::start_lifetime_as` (C++23), erroneous behaviour for uninitialised reads (adopted in C++26: reading an uninitialised automatic variable is "erroneous", not UB, unless marked `[[indeterminate]]`), and how Alive2 verifies that optimisations respect UB semantics.

## In my work

Prompts:
- Where does UB typically hide in kernel code that reinterprets buffers (int8/int32 views, packed formats)?
- How do you tell a compiler bug from UB in your source when a kernel misbehaves only at -O2?

## Across the industry

| Language | Approach |
|---|---|
| C / C++ | UB for speed; sanitizers to find it |
| Rust | no UB in safe code; `unsafe` blocks carry the same obligations |
| Zig | safety checks in debug builds, UB in release-fast |
| CUDA C++ | C++ rules plus device-specific UB (e.g. races in shared memory) |

## Gotchas

- **"It works" doesn't mean no UB.**
- **Casting pointers to reinterpret data.**
- **Relying on wraparound of signed integers.**
- **Assuming UB only affects the line where it happens.**

## Recall
- Q:: What does undefined behaviour mean? ;; A:: The standard imposes no requirements on what the program does, for the whole execution, not just after the UB.
- Q:: Name five common sources of UB. ;; A:: Signed overflow, out-of-bounds access, null dereference, use-after-free, uninitialised reads (also strict aliasing, data races, bad shifts).
- Q:: How do you type-pun a float to its bits legally? ;; A:: `std::bit_cast<uint32_t>(f)` in C++20, or std::memcpy into a uint32_t.
- Q:: Is unsigned overflow UB? ;; A:: No, unsigned arithmetic wraps modulo 2ⁿ; only signed overflow is UB.
- Q:: Which tools catch UB at runtime? ;; A:: UBSan (-fsanitize=undefined), ASan for memory errors, TSan for data races, MSan for uninitialised reads.
- Q:: Why can a null check disappear after a dereference? ;; A:: Dereferencing a null pointer is UB, so after `*p` the compiler may assume p is non-null and delete a later `if (!p)` check.

## You can now…
- [ ] List common sources of UB.
- [ ] Explain how optimisers exploit signed overflow, aliasing and null dereference.
- [ ] Type-pun legally with memcpy or bit_cast.
- [ ] Use sanitizers and flags to find or neutralise UB.

## References
- J. Regehr, *A Guide to Undefined Behavior in C and C++* (blog series).
- C. Lattner, *What Every C Programmer Should Know About Undefined Behavior* (LLVM blog).
- cppreference.com: undefined behavior; Clang UBSan documentation.
