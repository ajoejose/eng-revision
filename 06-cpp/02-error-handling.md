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

> **Prereqs:** [language core](01-language-core.md), [classes and RAII](03-classes-and-raii.md) · **Home of:** exceptions and unwinding, exception-safety guarantees, noexcept, error codes, optional/expected, contracts · **Used by:** [value categories and move](04-value-categories-and-move.md), [modern library](13-modern-library.md), [idioms](15-idioms.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Exceptions** separate the error path from the normal path. With table-based ("zero-cost") unwinding, the non-throwing path has no extra instructions; throwing costs microseconds and grows with stack depth.
- Unwinding runs the destructors of every fully constructed object, so with [RAII](03-classes-and-raii.md) nothing leaks. **Catch by `const&`**: catching by value slices and copies.
- Three **exception-safety guarantees**: *basic* (no leaks, object still valid), *strong* (commit or roll back, usually copy-and-swap), *nothrow* (never fails: destructors, swaps, moves).
- **`noexcept`** is a promise: if an exception escapes, `std::terminate`. It also changes behaviour: `std::vector` only moves elements on growth if the move constructor is `noexcept`; otherwise it copies.
- Without exceptions: `std::optional<T>` (maybe a value), `std::expected<T, E>` (C++23, value or error, with `and_then`/`transform`), `std::error_code`, `[[nodiscard]]`. LLVM/MLIR, Google and most embedded code ban exceptions.

**Must-know numbers**
- Throw + catch across a few frames: roughly 1 µs or more on a modern x86 core, versus ~1 ns for checking a return code. Use exceptions for rare failures, never for loop control.
- 17 `push_back`s into an empty vector (×2 growth): 31 element relocations. They're moves if the move is `noexcept`, copies otherwise (see the lab).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you report failure from a constructor?* — Throw. Already-constructed members and bases are destroyed; the object's own destructor does not run because it never existed. Without exceptions, use a factory returning `std::expected<T, E>` (or `T` + `bool valid()`) and keep the constructor trivial.
2. *Implement assignment with the strong guarantee.* — Copy-and-swap: build the new state in a temporary (may throw, `*this` untouched), then swap it in with `noexcept` swaps. Cost: a full copy even when it could have reused storage.
3. *optional vs expected vs exceptions?* — optional when "no value" needs no explanation (a lookup miss). expected when the caller should handle a specific error locally (parse, allocate). Exceptions when failure is rare and handled far up the stack, and the codebase allows them.

</details>
<!-- p0:end -->

---

## Why it exists

A function deep in a call stack discovers it can't do its job: an allocation failed, a file is corrupt, a device didn't respond. Someone higher up knows what to do (retry, fall back, report). Error handling is how the failure travels from one to the other without leaking resources or leaving objects half-modified. C++ offers several mechanisms with different costs and visibility; codebases pick one deliberately, and interviews probe whether you can reason about each.

## Mental model

```
mechanism          cost on success   cost on failure   visible in the signature      ignorable?
exceptions         ~0 instructions   high (unwind)     no (only noexcept says "no")  no: propagates
error codes        a branch          a branch          yes (return type)             yes, silently
optional/expected  a branch          a branch          yes                           harder ([[nodiscard]])
abort/terminate    0                 program dies      no                            no
```

Exceptions are a non-local `return` that unwinds every frame in between, running destructors on the way. Error values are ordinary return values the caller must check.

## Core concepts

### 1. How throwing works

```cpp
void inner() { Guard g("inner"); throw std::runtime_error("boom"); }
void outer() { Guard g("outer"); inner(); }
// try { outer(); } catch (const std::exception& e) { ... }
// log: +outer +inner -inner -outer caught:boom
```

1. `throw` allocates the exception object (outside the stack, via `__cxa_allocate_exception` in the Itanium ABI) and calls the unwinder.
2. **Search phase:** the unwinder walks the stack using the `.eh_frame` tables and each function's language-specific data to find a matching `catch`. If none exists, `std::terminate` (and the stack may not be unwound at all).
3. **Cleanup phase:** it walks again, running destructors (landing pads) in each frame, then enters the handler.

Because all of this lives in tables, the happy path needs no extra instructions: that's "zero-cost". The costs are elsewhere: binary size (tables, landing pads), some optimisations blocked around calls that may throw, and a slow throw.

### 2. Catching

```cpp
try { ... }
catch (const DerivedErr& e) { ... }   // most derived first: handlers are tried in order
catch (const std::exception& e) { ... }
catch (...) { log("unknown"); throw; }  // `throw;` rethrows the original object
```

- **Catch by `const&`.** By value copies and **slices**: catching `DerivedErr` as `BaseErr` by value calls the base's `what()`.
- `throw;` rethrows the current exception unchanged; `throw e;` throws a sliced copy of the static type.
- To carry an exception across threads, capture it with `std::current_exception()` into a `std::exception_ptr` and `std::rethrow_exception` on the other side (this is what `std::future` does internally).
- Throw types derived from `std::exception`, by value. Never throw pointers.

### 3. Exception-safety guarantees

| Guarantee | Promise if an exception is thrown | Typical technique |
|---|---|---|
| **nothrow** | it can't happen | destructors, `swap`, moves, `noexcept` operations on PODs |
| **strong** | state is exactly as before the call | do the work on a copy, then commit with nothrow swaps |
| **basic** | no leaks, invariants hold, but the value may have changed | RAII everywhere, careful ordering |
| none | anything | avoid |

```cpp
struct Config {
  std::vector<int> values;  std::string name;
  void update(const std::vector<int>& v, const std::string& n) {   // strong
    Config tmp{values, name};   // may throw: *this untouched
    tmp.values = v;             // may throw
    tmp.name = n;               // may throw
    swap(tmp);                  // noexcept: commit
  }
  void swap(Config& o) noexcept { values.swap(o.values); name.swap(o.name); }
};
```

The same function written as `values = v; name = n;` gives only the basic guarantee: if the second assignment throws, `values` is new and `name` is old. The standard library documents a guarantee for every operation, e.g. `vector::push_back` is strong (if the element's move is `noexcept` or it's copyable).

### 4. `noexcept`

- `void f() noexcept;` — if an exception escapes, `std::terminate` is called. The compiler can skip unwind tables for callers' landing pads around `f`.
- `noexcept(expr)` as an operator asks "can this expression throw?" at compile time; `noexcept(cond)` on a declaration makes it conditional: `void swap(T& a, T& b) noexcept(std::is_nothrow_move_constructible_v<T>)`.
- **Destructors are implicitly `noexcept`.** Throwing from one terminates.
- Since C++17, `noexcept` is part of the function type: a `void(*)() noexcept` can't point to a throwing function.

Why it matters for performance: `std::vector` must keep the strong guarantee when it grows. Moving elements into the new buffer would destroy the old ones if a move threw halfway, so it uses `std::move_if_noexcept`: **moves if the move constructor is `noexcept`, otherwise copies.** The lab measures 31 relocations for 17 `push_back`s: all moves with `noexcept`, all copies without. Mark move constructors, move assignments, `swap` and destructors `noexcept`. Don't mark functions that allocate or call things that can fail.

### 5. Constructors, destructors and exceptions

- A constructor has no return value, so **throwing is the only way to report failure** from it. If a constructor throws, members and bases that were already constructed are destroyed in reverse order; the object's destructor does **not** run.
- This is why a class holding two raw resources leaks if the second acquisition throws: the first is never released. Hold each resource in its own RAII member and the problem disappears.
- A **function-try-block** catches exceptions from the member-initialiser list, but it must rethrow (falling off the end rethrows automatically); it's for logging or translating the exception.
- Never let an exception leave a destructor. If cleanup can fail (flushing a file), offer an explicit `close()` that reports errors, and have the destructor swallow and log.

### 6. Error values

**Error codes.** C-style `int`/`errno`, or `std::error_code` (a value plus a category, comparable with `std::errc` conditions). Cheap and explicit but easy to ignore: mark functions `[[nodiscard]]`.

**`std::optional<T>`** (C++17) when absence needs no explanation:
```cpp
std::optional<int> parse_digit(char c);
int d = parse_digit(c).value_or(-1);
```

**`std::expected<T, E>`** (C++23) when it does. It holds either a `T` or an `E`, and C++23's monadic operations chain fallible steps without nested `if`s:

```cpp
std::expected<int, Err> alloc(int bytes);       // value or Err
std::expected<int, Err> to_tiles(int lines);
auto r = alloc(512)
           .and_then(to_tiles)                     // runs only on success, returns expected
           .transform([](int t) { return t * 10; }) // maps the value
           .or_else([](Err e) { return fallback(e); });  // runs only on error
if (!r) log(r.error());
```

`.value()` on an error throws `std::bad_expected_access<E>`; `*r` on an error is UB.

### 7. Choosing

| Situation | Use |
|---|---|
| Programmer error (broken invariant, bad index in internal code) | `assert` / contracts; crash early in debug builds |
| Rare failure handled far away, exceptions allowed | exception |
| Expected failure handled by the caller (parse, lookup, validate) | `expected` / `optional` |
| Hot path, C API boundary, interrupt handler, `-fno-exceptions` build | error code or `expected` |
| Constructor failure, no exceptions | factory function returning `expected<T, E>` |
| Unrecoverable (out of memory in a kernel driver, corrupted state) | log and abort |

### 8. Building without exceptions

`-fno-exceptions` (GCC/Clang) makes `throw` a compile error in your code, removes unwind tables for C++ (smaller binaries) and turns standard-library throws into `abort()`. Consequences: `new` failing aborts, constructors can't report failure (use factories), and `vector::at` out of range aborts. LLVM, Chromium and most embedded firmware build this way. `-fno-rtti` often goes with it.

### 9. Assertions and contracts

`assert(cond)` checks programmer assumptions in debug builds and disappears with `-DNDEBUG`. **C++26 contracts** add `pre(cond)` and `post(r: cond)` on declarations and `contract_assert(cond)` in bodies, with a build-time choice of semantics (ignore, observe, enforce, quick-enforce). They document and check preconditions without macros.

### 🔬 P2: The costs nobody mentions

**"Zero-cost" isn't zero.** Unwind tables and landing pads add a noticeable share of code size in C++-heavy binaries (commonly 5–15%; measure with `size` or bloaty on your own build). Calls to functions that may throw act as barriers for some optimisations, because the compiler must keep state consistent for the landing pad. Marking leaf functions `noexcept` lets callers drop landing pads.

**Throw cost and concurrency.** A throw allocates, runs the personality routine for each frame and does two stack walks. In heavily multithreaded programs, the unwinder's lookup of FDE tables used to take a global lock (`dl_iterate_phdr`); GCC 13's libgcc made registration lock-free. Either way, a throw per request in a server is a design bug.

**Exceptions and ABI boundaries.** Letting an exception cross a C function, a `dlopen`ed plugin built with a different runtime, or a callback from a C library is undefined. Catch at the boundary and convert to an error code. `extern "C"` functions called from C should be `noexcept`.

**Error types that must be checked.** LLVM's `llvm::Error` and `llvm::Expected<T>` assert in debug builds if destroyed without being checked, turning "forgot to check the error" from a silent bug into a crash in tests. `[[nodiscard]]` is the weaker standard version. Rust's `#[must_use]` on `Result` is the same idea.

**Static exceptions (P0709, "Herbceptions").** A proposal to make exceptions value-based, cheap and deterministic; it hasn't been adopted. `std::expected` covers much of the need today.

## In my work

- **MLIR/LLVM:** no exceptions. Passes return `LogicalResult` (`success()`/`failure()`) or `FailureOr<T>`; diagnostics are attached to the operation (`op->emitError() << "unsupported tile size"`), so the error points at the IR that caused it. Pattern rewrites report "didn't match" with `failure()`, which is control flow, not an error.
- **Host runtimes:** XRT's C++ API throws `std::system_error`-style exceptions, while C driver APIs return status codes. Wrapper layers that must not throw (callbacks from C, plugin boundaries) catch everything and convert. Device-side failures (a kernel timeout, an AIE core hang) arrive asynchronously, so they become a status on a run handle that the host polls or waits on, not an exception at the point of failure.
- **Kernels:** no error handling at all inside the hot loop; preconditions are checked once at dispatch (shapes, alignment, buffer sizes) and enforced with `static_assert` where they're compile-time.

Prompt: which errors in an accelerator stack are programmer errors (assert), which are expected (return an error), and which are environmental (device lost: abort the context and report)?

## Across the industry

| Codebase / language | Style |
|---|---|
| LLVM / MLIR | no exceptions; `Error`/`Expected<T>` (must be checked), `LogicalResult`, diagnostics |
| Google C++ | no exceptions; `absl::Status` / `absl::StatusOr<T>` |
| Standard library, most application code | exceptions |
| Linux kernel (C) | negative errno return values, `goto` cleanup |
| Rust | `Result<T, E>` with `?` to propagate; `panic!` for bugs |
| Go | `(value, err)` return pairs |

## Gotchas

- Catching by value slices; catching `std::exception` by value loses the message of derived types.
- `throw e;` inside a handler slices; use `throw;`.
- A `noexcept` function that calls something that throws compiles fine and terminates at run time.
- A class with two raw resources leaks the first if acquiring the second throws.
- `std::optional<T&>` didn't exist until C++26; before that use `T*` or `std::reference_wrapper`.
- `*expected` / `*optional` without checking is UB; `.value()` throws.
- `[[nodiscard]]` on the function, not just the type, if only some functions' results matter.

## Lab

[`labs/cpp/02_error_handling.cpp`](../labs/cpp/02_error_handling.cpp) traces unwinding order, shows slicing in `catch`, compares strong and basic guarantees, counts vector copies vs moves with and without `noexcept`, chains `std::expected`, and moves an exception across threads with `exception_ptr`.

Predict before running:
1. With `Elem<false>` (throwing move), how many copies for 17 `emplace_back`s? Why not 17?
2. Remove `noexcept` from `Config::swap`. Does anything change at run time? What would change if `swap` could actually throw?
3. Mark `inner()` as `noexcept`. What happens to the log, and is `-outer` printed?

## Recall
- Q:: What happens to already-constructed members when a constructor throws? ;; A:: They're destroyed in reverse order; the object's own destructor does not run.
- Q:: Why catch exceptions by const reference? ;; A:: Catching by value copies and slices derived exceptions, losing their dynamic type and data.
- Q:: Difference between `throw;` and `throw e;` in a handler? ;; A:: `throw;` rethrows the original object; `throw e;` throws a copy of e's static type (slicing).
- Q:: State the three exception-safety guarantees. ;; A:: Basic (no leaks, valid state), strong (commit or roll back), nothrow (never fails).
- Q:: How does copy-and-swap give the strong guarantee? ;; A:: All throwing work happens on a temporary copy; the commit is a sequence of noexcept swaps.
- Q:: What happens if an exception escapes a noexcept function? ;; A:: std::terminate is called (unwinding may not happen).
- Q:: Why does std::vector copy instead of move when growing, sometimes? ;; A:: It uses move_if_noexcept to keep the strong guarantee: if the element's move constructor isn't noexcept (and it's copyable), it copies.
- Q:: What does "zero-cost exceptions" mean, and what does it still cost? ;; A:: No extra instructions on the non-throwing path; costs are code size (tables, landing pads), blocked optimisations around throwing calls, and a slow throw.
- Q:: What does `alloc(n).and_then(f).transform(g)` do on std::expected? ;; A:: Calls f (returning an expected) only on success, then maps the value with g; an error passes through unchanged.
- Q:: How do you move an exception from a worker thread to the main thread? ;; A:: Capture std::current_exception() into a std::exception_ptr and call std::rethrow_exception on the other thread.
- Q:: Effects of -fno-exceptions? ;; A:: throw is a compile error, standard-library throws become abort, no unwind tables; constructors need factories to report failure.
- Q:: What do C++26 contracts add? ;; A:: pre/post conditions on declarations and contract_assert, with a build-time choice of checking semantics.

## You can now…
- [ ] Explain how unwinding works and what "zero-cost" really costs
- [ ] Write handlers that don't slice and rethrow correctly
- [ ] State the three guarantees and implement strong with copy-and-swap
- [ ] Explain why noexcept moves change vector's behaviour, and mark the right functions noexcept
- [ ] Report constructor failure with and without exceptions
- [ ] Choose between exceptions, error codes, optional, expected and assert for a given failure

## References
- cppreference: Exceptions, noexcept specifier, std::expected, std::error_code
- H. Sutter, *Exceptional C++* (exception safety items); D. Abrahams, "Exception-Safety in Generic Components" (2000)
- LLVM Programmer's Manual: Error handling (`Error`, `Expected<T>`)
