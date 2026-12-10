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

> **Prereqs:** [language core](01-language-core.md), [object model](06-object-model-and-abi.md), [reading assembly](../01-foundations/05-reading-assembly.md) · **Home of:** what UB is and why it exists, the UB catalogue, how optimisers exploit it (with measured examples), strict aliasing and legal type punning, `restrict`, lifetime and `launder`, erroneous behaviour, assumptions, tools for finding UB · **Used by:** [sanitizers](../09-debugging-profiling/02-sanitizers.md), [scalar optimisations](../13-compilers/07-scalar-optimizations.md), [vectorisation](../13-compilers/10-vectorization.md), [miscompile runbook](../16-production-engineering/06-runbook-miscompile.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Undefined behaviour** means the standard places *no requirements* on the program, for the whole execution, including code that ran before the UB ("time travel"). It's different from **unspecified** (one of several outcomes, e.g. argument evaluation order), **implementation-defined** (documented, e.g. `sizeof(long)`) and C++26's **erroneous** behaviour (a wrong but bounded outcome, e.g. reading an uninitialised local).
- Compilers **assume UB never happens** and optimise on that assumption: signed overflow can't happen (so `x + 1 > x` is `true` and loop counters can be widened for vectorisation), an `int*` and a `float*` don't alias (strict aliasing), a dereferenced pointer isn't null (later null checks are deleted), reading an uninitialised variable can produce anything.
- The common UB: signed overflow, out-of-bounds access, null/dangling/misaligned dereference, use-after-free, data races, uninitialised reads, strict-aliasing violations, shifting by ≥ the bit width or a negative amount, division by zero (and `INT_MIN / -1`), missing `return` in a non-void function, modifying a `const` object.
- **Legal type punning:** `std::memcpy` (optimised to a register move) or `std::bit_cast` (C++20); `char`/`unsigned char`/`std::byte` may read any object. Unions for punning and casting `float*` to `int*` are UB in C++.
- **Find it with tools**: UBSan (`-fsanitize=undefined`), ASan, MSan, TSan, `-Wall -Wextra`, constant evaluation, hardened standard libraries. Then fix the code; `-fwrapv` and `-fno-strict-aliasing` are band-aids that cost performance.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why does C++ have undefined behaviour at all?* — So that compilers can generate fast code for every architecture without checks: no overflow checks on `int` arithmetic, no bounds checks, no null checks, free choice of evaluation strategies, and strong aliasing assumptions for vectorisation and reordering. The price is that a bug can do anything, and optimisation can make it look far from its cause.
2. *Show how signed overflow being UB helps the optimiser.* — `for (int i = 0; i < n; ++i) a[i] = ...` on 64-bit: since `i` can't overflow, the compiler can promote it to a 64-bit induction variable, compute the trip count `n` exactly and vectorise without wrap-around checks. With `-fwrapv`, `(x * 2) / 2` can no longer fold to `x` (the lab shows −1 vs 2147483647 for `INT_MAX`).
3. *How do you reinterpret a float's bits as an int legally?* — `std::bit_cast<uint32_t>(f)` (C++20) or `std::memcpy(&u, &f, 4)`. Both compile to a single move. `*(uint32_t*)&f` violates strict aliasing; a union read of the inactive member is UB in C++ (GCC and Clang document it as an extension).

</details>
<!-- p0:end -->

---

## Why it exists

C and C++ were designed to map directly to many machines with different integer representations, alignment rules and trap behaviour, and to be as fast as hand-written assembly. Rather than specify (and force checks for) what happens on overflow, out-of-bounds access or a null dereference, the standard declares those programs undefined. Modern optimisers turn that into a powerful tool: every "this can't happen" is a fact they can use to delete checks, reorder memory accesses, widen loop counters and vectorise. For people writing kernels and compilers, UB is unavoidable knowledge: it explains miscompile reports that are really source bugs, why a kernel vectorises in one form and not another, and why LLVM IR has `poison`, `nsw` and `noalias`.

## Mental model

The compiler is allowed to assume a **contract**: your program never executes UB. Every optimisation is correct *for programs that keep the contract*. If you break it, the generated code can be anything consistent with the assumptions, which often looks like "the compiler deleted my check" or "this works at -O0 and fails at -O2".

```
 source:   int v = *p;              compiler reasons:   "*p happened, so p != nullptr"
           if (p == nullptr) ...                         "so this branch is dead"      → deleted
           return v;

 measured (labs/cpp/ub/run.sh, GCC 13 x86-64):
   read_then_check at -O2:   mov (%rdi),%eax ; ret          (no null check left)
```

**Where the model breaks:** compilers don't hunt for UB to punish it; they apply many small, locally valid rewrites, and the surprising result is the combination. That's also why UB bugs move or vanish when you add a `printf`.

## Core concepts

### 1. Kinds of "not fully defined"

| Category | Meaning | Example |
|---|---|---|
| **undefined** | no requirements at all, for the whole run | signed overflow, out-of-bounds, data race |
| **erroneous** (C++26) | a bug with a bounded effect: the value is unspecified but there's no UB; tools may diagnose | reading an uninitialised automatic variable |
| **unspecified** | one of a set of allowed outcomes, not documented | order of evaluating function arguments; whether string literals are pooled |
| **implementation-defined** | the implementation chooses and documents | `sizeof(long)`, whether `char` is signed, right-shift of negative numbers (before C++20) |

### 2. The UB catalogue

| Category | Examples | What the optimiser assumes | Detected by |
|---|---|---|---|
| Arithmetic | signed overflow; `x / 0`; `INT_MIN / -1`; shift by ≥ width or negative; float→int conversion out of range | results are in range | UBSan |
| Memory | out-of-bounds read/write; null, dangling or misaligned dereference; use-after-free; double free | accesses are valid | ASan, UBSan (alignment, null), hardened libraries |
| Lifetime | using an object outside its lifetime; returning a reference to a local; accessing a replaced object through an old pointer | objects are alive when used | ASan (use-after-scope/return) |
| Types | strict-aliasing violation; calling through a function pointer of the wrong type; `static_cast` downcast to the wrong type | different types don't alias | TySan (Clang 20+), UBSan (`-fsanitize=vptr`, `function`) |
| Initialisation | reading an indeterminate value (erroneous in C++26) | — | MSan, Valgrind, `-Wuninitialized` |
| Concurrency | data races | no other thread touches non-atomic data | TSan |
| Control flow | falling off the end of a non-void function; `std::unreachable()` reached; infinite loop with no side effects (pre-C++26 for trivial loops) | it doesn't happen | `-Wreturn-type`, UBSan |
| Library | violating preconditions (`v[i]` with `i >= size()`, `std::sort` with a non-strict-weak ordering, `*opt` on empty) | preconditions hold | hardened mode, `_GLIBCXX_ASSERTIONS` |
| Const | modifying an object defined `const` (via `const_cast`) | const objects don't change | — |

### 3. How optimisers use UB: measured

The [`labs/cpp/ub/`](../labs/cpp/ub/run.sh) demos compile deliberately broken functions with different flags (GCC 13, x86-64):

```cpp
int twice_then_half(int x) { return (x * 2) / 2; }   // folds to `return x;`
bool plus_one_is_bigger(int x) { return x + 1 > x; } // folds to `return true;`
```
| Flags | `twice_then_half(INT_MAX)` | `plus_one_is_bigger(INT_MAX)` |
|---|---|---|
| `-O0` / `-O2` | 2147483647 | 1 |
| `-O2 -fwrapv` (overflow wraps) | −1 | 0 |
| `-O2 -fsanitize=undefined` | *runtime error: signed integer overflow* | |

```cpp
int store_both(int* i, float* f) { *i = 1; *f = 2.0f; return *i; }   // called with f == (float*)i
```
| Flags | result |
|---|---|
| `-O0` | `0x40000000` (the float's bits: the second store overwrote the int) |
| `-O2` | `0x1` (strict aliasing: "an int and a float can't overlap", so return the constant 1) |
| `-O2 -fno-strict-aliasing` | `0x40000000` |

```cpp
int pick(bool flag) { int r; if (flag) r = 7; return r; }
```
| Compiler / flags | `pick(false)` |
|---|---|
| GCC `-O0` | 0 (whatever was on the stack) |
| GCC/Clang `-O2` | 7 (the only defined value r could have, so the branch is removed) |
| Clang `-O2 -ftrivial-auto-var-init=zero` | 0 |
| Clang `-O2 -ftrivial-auto-var-init=pattern` | −1431655766 (`0xAAAAAAAA`: an obvious poison pattern) |

The general patterns:
- **Signed overflow** → algebraic simplification (`x*2/2 → x`, `x+1 > x → true`), loop induction variables widened to 64 bits, exact trip counts, vectorisation without wrap checks.
- **Strict aliasing** (type-based alias analysis) → loads kept in registers across stores to unrelated types, reordering, vectorisation.
- **Null dereference** → later null checks removed.
- **Uninitialised reads** → the value can be chosen to simplify code (LLVM's `undef`/`poison`).
- **Infinite loops without side effects** → the loop may be assumed to terminate and removed (C++26 exempts trivial infinite loops like `while (true);`, which embedded code uses).

### 4. Strict aliasing and legal type punning

An object may be accessed only through a glvalue of:
- its own type (ignoring cv-qualifiers), or the signed/unsigned variant of it;
- `char`, `unsigned char` or `std::byte` (can read and write any object's bytes);
- an aggregate or union type that contains one of the above among its members.

Everything else is UB, which is what lets the compiler assume a `float*` store doesn't change an `int` it has in a register.

| Want | Legal way |
|---|---|
| float bits as an integer | `std::bit_cast<std::uint32_t>(f)`, or `std::memcpy` |
| read an int32 from a byte buffer at any offset | `std::memcpy(&v, p, 4)` (one `mov` on x86; handles misalignment) |
| inspect an object's bytes | `reinterpret_cast<const unsigned char*>(&obj)` |
| treat a received byte buffer as a struct | `memcpy` into a struct; C++23 `std::start_lifetime_as<T>(p)` for in-place |
| SIMD loads from a byte pointer | the intrinsics' unaligned-load functions (`_mm256_loadu_si256`), which are defined to take any pointer |

`memcpy` with a small constant size is always inlined into loads and stores; it's not a function call. GCC and Clang allow union punning as a documented extension, but other compilers and constant evaluation don't.

### 5. Pointer aliasing and `restrict`

Two pointers of the same type may alias, so for

```cpp
void add_into(float* dst, const float* src, int n) { for (int i = 0; i < n; ++i) dst[i] += src[i]; }
```

the compiler must assume `dst` and `src` overlap (`add_into(a + 1, a, 8)` computes a running sum, and the lab checks it gets the right answer). To vectorise it emits a run-time overlap check and two versions of the loop, or doesn't vectorise at all in more complex loops. `__restrict` (GCC/Clang/MSVC extension; `restrict` in C99) promises no overlap: one fast version, no checks. Breaking the promise is UB. Other ways to give the compiler the same knowledge: copy to locals, process in tiles you load explicitly, or use types it can reason about (`std::mdspan` accessors with restrict semantics, MLIR's `noalias` on memref arguments).

### 6. Signed overflow, loop indices and performance

```cpp
for (int i = 0; i < n; ++i) a[i] = b[i] * s;          // good: i can't wrap, widened to 64-bit
for (unsigned i = 0; i < n; ++i) a[i] = b[i] * s;     // i may wrap at 2^32: harder to prove
for (std::size_t i = 0; i < n; ++i) a[i] = b[i] * s;  // good: 64-bit, no wrap within an array
```

A 32-bit `unsigned` index has defined wrap-around, so the compiler must preserve it; on 64-bit targets that can block address-mode folding or vectorisation in complex loops. Use `int`/`ptrdiff_t` or `size_t`, not 32-bit `unsigned`, for loop indices.

When you need defined overflow behaviour: unsigned types (wrap); `__builtin_add_overflow`/`_mul_overflow` (check and report); C++26 `std::add_sat`/`sub_sat`/`mul_sat` (saturate, as DSP and quantised kernels need); `std::midpoint` (no overflow); and `-fwrapv` only as a temporary measure for legacy code.

### 7. Lifetime, placement new and `std::launder`

```cpp
alignas(Desc) std::byte storage[sizeof(Desc)];
Desc* d = ::new (storage) Desc{1, 0.5f};        // lifetime starts
d->~Desc();
Desc* d2 = ::new (storage) Desc{2, 0.25f};      // a new object in the same storage
// d->id: UB if Desc has const or reference members; use d2, or:
std::launder(reinterpret_cast<Desc*>(storage))->id;
```

- Storage isn't an object: you get an object with a definition, `new`, placement new, or (C++20) by **implicit creation** of implicit-lifetime types in storage from `malloc`, `operator new`, `memcpy`, `memmove` or `std::bit_cast`.
- `std::launder` gets a usable pointer to a new object when the old pointer can't be used (the type has `const`/reference members, or you only have a pointer to the storage).
- C++23 `std::start_lifetime_as<T>(p)` declares that a `T` exists at `p` with the bytes already there: the legal way to view a DMA'd or memory-mapped buffer as a struct.

### 8. Alignment

Dereferencing a pointer that isn't suitably aligned for its type is UB, even on x86 where unaligned loads usually work: the compiler may use aligned vector instructions (`movaps`) that fault, or assume low address bits are zero. Read through `memcpy` or unaligned intrinsics, allocate with `alignas`/aligned `new`, and tell the compiler about alignment you *know* with `std::assume_aligned<64>(p)` (C++20).

### 9. Evaluation order

C++17 fixed many orderings: `a.b`, `a->b`, `a[b]`, `a << b`, `a >> b`, assignment (right side first), and `f(args)` (function expression before arguments). Function arguments are still evaluated in an unspecified order (but not interleaved). `i = i++ + 1` is defined since C++17; `i++ + i++` and `f(i++, i++)` with the same `i` in unsequenced positions is still UB/unspecified. Don't write either.

### 10. Telling the compiler what you know

| Tool | Meaning | Risk |
|---|---|---|
| `[[assume(expr)]]` (C++23) | expr is true here; not evaluated | UB if false |
| `std::unreachable()` (C++23) | control never reaches here | UB if reached |
| `std::assume_aligned<N>(p)` (C++20) | p is N-aligned | UB if not |
| `[[likely]]` / `[[unlikely]]` (C++20) | branch-probability hints | none (just layout) |
| `__restrict` | no aliasing between these pointers | UB if they alias |
| `noexcept` | no exceptions escape | terminate if one does |

Use them where profiling shows the compiler is generating checks it can't remove, and guard them with asserts in debug builds (`assert(tile > 0); [[assume(tile > 0)]];`).

### 11. Finding UB

| Tool | Finds | Cost |
|---|---|---|
| `-Wall -Wextra -Werror` | many uninitialised uses, missing returns, sign issues | free |
| UBSan `-fsanitize=undefined` | overflow, shifts, null, alignment, bounds of arrays with known size, invalid enum/bool values, vptr | ~1.2–2× |
| ASan `-fsanitize=address` | out-of-bounds (heap, stack, globals), use-after-free/return/scope, double free, leaks | ~2× time, 2–3× memory |
| MSan (Clang) | uninitialised reads | ~3×; whole program incl. libraries must be instrumented |
| TSan `-fsanitize=thread` | data races, lock-order inversions | 5–15× |
| TySan (Clang 20+, `-fsanitize=type`) | strict-aliasing violations | new |
| Hardened libraries (`_GLIBCXX_ASSERTIONS`, libc++ hardening, C++26 hardened mode) | library precondition violations (`v[i]` out of range) | a few % |
| `static_assert(f())` on constexpr code | any UB on the evaluated path | compile time |
| Valgrind memcheck | invalid accesses, uninitialised values, without recompiling | 20–50× |

Run tests under ASan+UBSan in CI, TSan for concurrent code, and fuzz parsers and decoders with sanitizers on ([sanitizers](../09-debugging-profiling/02-sanitizers.md)).

### Running example: reinterpreting an int8 buffer for vector loads

A quantised kernel receives activations as `const int8_t*` and wants to load four at a time as `int32_t`:

```cpp
const int32_t* p32 = reinterpret_cast<const int32_t*>(bytes);   // UB twice:
int32_t w = p32[i];                                             // strict aliasing + maybe misaligned
```

Legal versions, all compiled to the same single load at `-O2`:

```cpp
int32_t w; std::memcpy(&w, bytes + 4 * i, 4);                   // aliasing- and alignment-safe
__m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(bytes + 32 * i));  // intrinsics allow it
auto* p32 = std::start_lifetime_as_array<int32_t>(buf, n);      // C++23, buffer suitably aligned
```

Or allocate the buffer as `int32_t`/`alignas(64)` from the start and view it as bytes through `unsigned char*`, which is always allowed.

### 🔬 P2: Deeper rules

**Pointer provenance.** A pointer isn't just an address; it carries which allocation it came from. Comparing or computing pointers across allocations, or turning an integer back into a pointer, raises provenance questions the standard is still clarifying (C's TS 6010 "PNVI-ae-udi" model). Compilers already use provenance: two pointers with the same address but different provenance may be assumed not to alias. Round-tripping pointers through `uintptr_t` is implementation-defined and can defeat optimisations.

**`undef`, `poison` and `freeze` in LLVM IR.** LLVM models UB lazily: `add nsw` produces `poison` on signed overflow (not immediate UB), and poison only causes UB when it reaches a side effect (a branch condition, a store address). `freeze` turns poison into an arbitrary fixed value. This lets LLVM hoist and speculate arithmetic safely ([scalar optimisations](../13-compilers/07-scalar-optimizations.md)). **Alive2** checks LLVM optimisations against these semantics and has found hundreds of real miscompiles.

**Erroneous behaviour (C++26) in detail.** Reading an uninitialised automatic variable now yields an *erroneous value* (implementation-chosen, typically a pattern), the program is still defined, and implementations are encouraged to diagnose. `[[indeterminate]]` on the variable restores the old UB for performance-critical code (large stack buffers you'll overwrite anyway). This standardises what `-ftrivial-auto-var-init` already did, and the lab shows GCC 13 doesn't yet apply it at `-O2` while Clang does.

**Why "it works at -O0" means nothing.** At -O0 most values live in memory and few assumptions are used, so UB often "works". At -O2 the same source is a different program. Some folds (like `x + 1 > x`) happen even at -O0 in GCC, so not even that is reliable. Report a miscompile only after the code is UBSan- and ASan-clean and you've reduced it (`creduce`, `cvise`) ([miscompile runbook](../16-production-engineering/06-runbook-miscompile.md)).

**Safety profiles and hardening.** C++26 adopted a hardened standard library mode and erroneous behaviour; broader proposals ("profiles") to statically ban unsafe constructs per TU were discussed but not adopted for C++26 *(verify)*. Large codebases meanwhile ship with `_GLIBCXX_ASSERTIONS`/libc++ hardening, `-ftrivial-auto-var-init=pattern`, and `-fstack-protector-strong` in production.

## In my work

- **Kernels** cast between byte buffers and typed vectors constantly (int8 activations, packed int4 weights, bf16 stored as `uint16_t`). Vendor intrinsics and `memcpy` are the defined path; `reinterpret_cast` between unrelated pointer types is a latent miscompile waiting for a new compiler version.
- **Compiler work:** many "miscompile" bug reports turn out to be UB in the input program, so the first step of triage is building the reproducer with `-fsanitize=undefined,address`. Conversely, a pass that introduces UB (an `nsw` flag that isn't justified, a speculated load that can fault) is a real compiler bug, and Alive2-style reasoning is how you prove it.
- **Host runtime:** structures received from firmware or read from a shared buffer are copied out with `memcpy` (or `start_lifetime_as`) and validated before use; shift amounts and sizes computed from user-provided shapes go through checked arithmetic.

Prompts:
- How would you convince yourself a reported miscompile isn't UB in the test case?
- Where would `[[assume]]` on tile sizes help a kernel compiled with a generic compiler, and what's the risk?

## Across the industry

| Language | Approach |
|---|---|
| C / C++ | UB for speed; sanitizers and hardening to find it |
| Rust | no UB in safe code; `unsafe` blocks may cause UB, checked by Miri; overflow panics in debug, wraps in release |
| Zig | "illegal behaviour" checked in safe build modes, UB in release-fast |
| Swift / Java / Go | overflow traps or wraps, bounds checks always on |
| LLVM IR | `poison`/`undef`, `nsw`/`nuw`/`exact` flags, `noalias`, verified with Alive2 |
| CUDA | same C++ rules, plus races and missing `__syncthreads()` checked by compute-sanitizer |

## Gotchas

- "It works at -O0" or "it works on my compiler".
- Testing for overflow after the fact: `if (a + b < a)` with signed ints is itself UB and may be deleted.
- `reinterpret_cast<int*>(&f)` and union punning in portable C++.
- `memset` of a non-trivial object, `memcpy` of a non-trivially-copyable one.
- Shifting `1 << 31` with `int` (UB before C++20; use `1u << 31`), or by a run-time amount that can reach the width.
- `abs(INT_MIN)`, `INT_MIN / -1`, `INT_MIN % -1`.
- Float→int conversion of NaN or out-of-range values (UB, not saturation; x86 gives `0x80000000`).
- `std::sort` with a comparator that isn't a strict weak ordering.
- A non-void function missing `return` on some path (optimised Clang builds can fall through into whatever code follows the function).

## Lab

- [`labs/cpp/14_ub_and_performance.cpp`](../labs/cpp/14_ub_and_performance.cpp) (in ctest, sanitizer-clean): the defined alternatives — `memcpy`/`bit_cast` punning, `char` access, unaligned loads, checked and saturating arithmetic, `std::midpoint`, safe shifts, placement new and `launder`, overlap-correct aliasing, `[[assume]]`/`std::unreachable`, C++17 evaluation order.
- [`labs/cpp/ub/run.sh`](../labs/cpp/ub/run.sh) (not in ctest, deliberately broken): builds the signed-overflow, strict-aliasing, uninitialised and null-check demos with different flags and prints the tables above. Run it with `CXX=clang++` too.

Try:
1. Run `ub/run.sh`, then rebuild `strict_aliasing.cpp` with `memcpy` instead of the pointer stores. Does `-O2` now agree with `-O0`?
2. Compile `add_into` and `add_into_restrict` at `-O3` on Compiler Explorer. Find the run-time overlap check in the first.
3. Build `uninitialised.cpp` with Clang `-fsanitize=memory` and read the report.

## Recall
- Q:: Difference between undefined, unspecified, implementation-defined and erroneous behaviour? ;; A:: Undefined: no requirements at all. Unspecified: one of several allowed outcomes, undocumented. Implementation-defined: documented choice. Erroneous (C++26): a bug with a bounded effect (e.g. uninitialised read gives some value), not UB.
- Q:: Why can the compiler fold `(x * 2) / 2` to `x` for int x? ;; A:: Signed overflow is UB, so it may assume x*2 doesn't overflow; with -fwrapv it can't.
- Q:: How does signed-overflow UB help loop vectorisation? ;; A:: A non-wrapping int induction variable can be widened to 64 bits and the trip count computed exactly, so no wrap-around checks are needed.
- Q:: What types may alias any object under strict aliasing? ;; A:: char, unsigned char and std::byte (plus the object's own type and its signed/unsigned variant).
- Q:: Two legal ways to read a float's bits as uint32_t? ;; A:: std::bit_cast<uint32_t>(f) and std::memcpy into a uint32_t; both compile to one move.
- Q:: Is union type punning legal in C++? ;; A:: No: reading an inactive union member is UB in C++ (C allows it; GCC/Clang allow it as an extension).
- Q:: Why might `int v = *p; if (!p) return -1;` lose its null check? ;; A:: Dereferencing p is UB if p is null, so the compiler infers p != nullptr and deletes the check.
- Q:: What does __restrict promise and buy? ;; A:: That the pointers don't overlap; the compiler can vectorise and reorder without run-time overlap checks. UB if broken.
- Q:: Why prefer int or size_t over 32-bit unsigned for loop indices on 64-bit targets? ;; A:: unsigned wraps at 2^32 (defined), which the compiler must preserve, blocking index widening and some vectorisation.
- Q:: When do you need std::launder? ;; A:: To access a new object created in storage previously used by another object, through an old pointer, when the type has const or reference members (or you only have a pointer to the storage).
- Q:: What does std::start_lifetime_as<T>(p) (C++23) do? ;; A:: Declares that a T exists at p with the existing bytes, making it legal to view a received byte buffer as a T in place.
- Q:: Name the sanitizer for each: overflow, use-after-free, uninitialised read, data race. ;; A:: UBSan, ASan, MSan, TSan.
- Q:: What changed for trivial infinite loops in C++26? ;; A:: Loops like while(true); are no longer UB (forward-progress assumption doesn't apply), which matters for embedded code.
- Q:: Is `i = i++ + 1;` UB in C++17? ;; A:: No: since C++17 the right side of an assignment is sequenced before the left, so it's defined (i becomes old i + 1). `i++ + i++` is still UB.

## You can now…
- [ ] Explain why UB exists and how it differs from unspecified, implementation-defined and erroneous behaviour
- [ ] List the common UB and what the optimiser assumes for each
- [ ] Show measured examples of overflow, aliasing, uninitialised and null-check optimisations
- [ ] Pun types legally with memcpy, bit_cast and start_lifetime_as
- [ ] Use restrict, assume, unreachable and assume_aligned deliberately
- [ ] Choose the right tool to find each kind of UB

## References
- J. Regehr, "A Guide to Undefined Behavior in C and C++" (blog series); C. Lattner, "What Every C Programmer Should Know About Undefined Behavior" (LLVM blog)
- cppreference: Undefined behavior, Object lifetime, reinterpret_cast (type aliasing), std::launder
- N. Lopes et al., "Alive2: Bounded Translation Validation for LLVM", PLDI 2021
