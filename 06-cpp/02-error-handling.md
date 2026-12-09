---
title: "Error handling"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Error handling

> **Prereqs:** [language core](01-language-core.md), [classes and RAII](03-classes-and-raii.md) · **Home of:** error handling · **Used by:** [modern library](12-modern-library.md), [idioms](14-idioms.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Exceptions** separate error handling from normal flow; with table-based ('zero-cost') implementations, the non-throwing path is fast and throwing is slow.
- `noexcept` promises no exceptions escape (a throw calls `std::terminate`); it enables optimisations such as moves in `std::vector`.
- Exception safety levels: **basic** (no leaks, valid state), **strong** (all-or-nothing), **nothrow**.
- Alternatives: error codes, `std::optional<T>` (value or nothing), C++23 `std::expected<T, E>` (value or error).
- Many embedded and kernel codebases disable exceptions (`-fno-exceptions`) for size and determinism.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When are exceptions a bad fit?* — Hard real-time or embedded code, hot paths where errors are common, across C APIs or ABI boundaries, and in codebases built with exceptions disabled.
2. *What does noexcept change?* — Throwing out of it calls std::terminate, and containers can choose faster move-based operations knowing it can't throw.
3. *optional vs expected?* — optional says 'maybe no value'; expected carries either a value or an error explaining why not.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Errors must reach someone who can handle them without leaking resources or leaving objects broken. C++ offers several mechanisms with different costs; codebases pick one deliberately (LLVM bans exceptions, most application code uses them).

## Mental model
```
mechanism          cost on success   cost on failure   visible in signature
exceptions         ~zero             high (unwind)     no (unless noexcept)
error codes        small (branches)  small             yes, but easy to ignore
optional/expected  small             small             yes, hard to ignore ([[nodiscard]])
```

## Core concepts
- **Exceptions**: `throw` unwinds the stack, running destructors (RAII cleans up), until a matching `catch`. Table-based implementations put unwind info in tables, so the non-throwing path has no extra instructions; throwing costs microseconds.
- **Exception-safety guarantees**: *basic* (no leaks, invariants hold), *strong* (commit-or-rollback; copy-and-swap), *nothrow* (destructors, swaps, moves ideally).
- **noexcept**: if an exception escapes, `std::terminate`. `vector` reallocation moves elements only if the move constructor is `noexcept` (otherwise it copies for the strong guarantee).
- **Destructors** are implicitly `noexcept`; throwing during unwinding terminates.
- **Error codes**: `std::error_code`, POSIX `errno`; mark returns `[[nodiscard]]`.
- **std::optional** when "no value" needs no explanation; **std::expected<T, E>** (C++23) when it does:
```cpp
std::expected<Buffer, Err> alloc(size_t n);
auto r = alloc(n).and_then(map_to_device).transform(size_of);
if (!r) log(r.error());
```
- **-fno-exceptions**: common in embedded, kernels, LLVM; `new` failure then aborts, and library code must not throw.
- **assert** / contracts (C++26) for programmer errors, not runtime conditions.

## In my work
LLVM/MLIR code uses `LogicalResult`, `FailureOr<T>` and `llvm::Expected<T>` (which must be checked, or it asserts in debug builds) instead of exceptions; diagnostics are emitted on the op (`op->emitError()`). Device runtimes return status codes (XRT throws in its C++ API, which wrappers often convert).

## Across the industry
| Codebase | Style |
|---|---|
| LLVM / MLIR | no exceptions; `Expected`, `LogicalResult`, diagnostics |
| Google style | no exceptions; `absl::Status` / `StatusOr` |
| Standard library, most apps | exceptions |
| Rust | `Result<T, E>`, `?` operator, panics for bugs |

## Gotchas
- Catch by const reference to avoid slicing.
- Don't use exceptions for normal control flow in hot paths.
- A function marked `noexcept` that throws terminates without unwinding guarantees.
- Ignoring an error code silently is the most common bug; use `[[nodiscard]]`.

## Recall
- Q:: Three exception-safety guarantees? ;; A:: Basic, strong, nothrow.
- Q:: What happens if an exception escapes a destructor during unwinding? ;; A:: std::terminate is called.
- Q:: What is 'zero-cost' exception handling? ;; A:: No runtime cost when nothing throws; the cost is paid via tables and unwinding when an exception happens.
- Q:: C++ version of std::expected? ;; A:: C++23.
- Q:: How do you build without exceptions in GCC/Clang? ;; A:: -fno-exceptions.

## You can now…
- [ ] Choose between exceptions, error codes, optional and expected
- [ ] State the three exception-safety guarantees and implement strong via copy-and-swap
- [ ] Explain why noexcept moves matter for vector

## References
- cppreference: Exceptions, noexcept, std::expected
- LLVM Programmer's Manual: Error handling (Expected, Error)
- Herb Sutter, *Exceptional C++*
