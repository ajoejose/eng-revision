---
title: "Compile-time programming"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compile-time programming

> **Prereqs:** [templates and generic code](08-templates-and-generic-code.md) · **Home of:** `constexpr` and its evolution, `consteval`, `constinit`, `if consteval`, `static_assert`, compile-time tables, template metaprogramming vs constexpr · **Used by:** [UB and performance](14-undefined-behaviour-and-performance.md), [vectorisation and registers](../15-kernels-hpc/03-vectorization-and-registers.md), [autotuning](../15-kernels-hpc/11-autotuning.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **`constexpr` function** *may* run at compile time when its arguments are constants and the result is needed as a constant; otherwise it runs at run time like any function. What it may contain grew every standard: one `return` (C++11) → loops and locals (C++14) → `if constexpr`, lambdas (C++17) → `new`/`delete`, `std::vector`/`std::string`, virtual calls, `try` (C++20) → `if consteval` (C++23) → exceptions and reflection (C++26).
- **`consteval`** (C++20) *must* run at compile time. **`constinit`** (C++20) guarantees a global is initialised at compile time (no static-init-order problems) but leaves it mutable. A **`constexpr` variable** is const and compile-time initialised.
- **`static_assert(cond, "msg")`** fails the build when a compile-time condition is false: tile budgets, struct layouts, type requirements.
- In kernels, compile-time tile sizes, vector widths and unroll factors let the compiler fully unroll loops, keep accumulators in registers and fold index arithmetic.
- **UB is a compile error during constant evaluation**, so `static_assert` on a constexpr function is a cheap UB detector for its logic.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *constexpr vs consteval vs constinit?* — constexpr function: may run at compile or run time. consteval function: every call must be a constant expression. constinit variable: must be initialised at compile time, but isn't const. A constexpr variable: const and compile-time initialised.
2. *Why make tile sizes compile-time constants?* — The compiler can fully unroll the loops, size register arrays, turn index math into constant offsets and check budgets with `static_assert`. With run-time sizes it must keep loops, bounds logic and spill-prone arrays.
3. *Does marking a function constexpr make it run at compile time?* — No. It's only evaluated at compile time where a constant is required (a `constexpr` variable, a template argument, `static_assert`, an array bound) or the optimiser chooses to fold it. Called with run-time arguments, it's an ordinary call. Use `consteval` to force it.

</details>
<!-- p0:end -->

---

## Why it exists

Work done at compile time costs nothing at run time and can't fail in production. Lookup tables, hashes of string keys, configuration validation and shape arithmetic can all be computed by the compiler. Before C++11 the only way was template metaprogramming (recursive templates as a functional language with terrible syntax). `constexpr` made compile-time code ordinary C++: the same function can run in the compiler and at run time. For kernels it's essential: compile-time constants (tile sizes, vector widths, unroll factors) let the compiler generate straight-line vector code.

## Mental model

The compiler contains an interpreter for C++ (the **constant evaluator**). Where the language requires a constant, it runs your code in that interpreter. The interpreter is strict: anything that would be undefined behaviour, any I/O, any call to a non-constexpr function, or any memory left allocated at the end is a compile error.

```
 constexpr int f(int n)          used where a constant is required?
         │                         ├── yes → evaluated by the compiler (error if impossible)
         │                         └── no  → ordinary run-time call (optimiser may fold it anyway)
 consteval int g(int n)  ────────────────► always evaluated by the compiler
```

## Core concepts

### 1. What constexpr functions may do, by standard

| Standard | Allowed in constexpr functions |
|---|---|
| C++11 | a single `return` expression (recursion for loops), literal types |
| C++14 | local variables, loops, `if`/`switch`, mutating locals, multiple returns |
| C++17 | `if constexpr`, constexpr lambdas, `std::array` and `<algorithm>` pieces become constexpr |
| C++20 | `new`/`delete` (freed before evaluation ends), `std::vector` and `std::string`, virtual calls, `try`/`catch` (no throwing), `dynamic_cast`, `union` member changes, `std::is_constant_evaluated`, `consteval`, `constinit` |
| C++23 | `if consteval`, `static constexpr` locals, non-literal variables and `goto` in non-evaluated paths, `<cmath>` and `<cstdlib>` functions, `std::unique_ptr`, `std::optional`/`variant` operations |
| C++26 | throwing and catching exceptions, `constexpr` placement new, more of the library (`std::stable_sort`, …), static reflection (`std::meta`) runs entirely at compile time |

```cpp
constexpr int fact11(int n) { return n <= 1 ? 1 : n * fact11(n - 1); }          // C++11
constexpr int fact14(int n) { int r = 1; for (int i = 2; i <= n; ++i) r *= i; return r; }  // C++14
constexpr int sum_of_squares(int n) {                                          // C++20
  std::vector<int> v(n);  std::iota(v.begin(), v.end(), 1);
  int s = 0;  for (int x : v) s += x * x;  return s;          // v is freed before the end: OK
}
static_assert(sum_of_squares(10) == 385);
```

A `std::vector` can be *used* inside constant evaluation but not *kept* (a `constexpr std::vector` variable is an error, because its heap memory would outlive the evaluation). Copy results into a `std::array` to keep them.

### 2. constexpr, consteval, constinit and const

| Keyword | On | Means |
|---|---|---|
| `const` | variable | can't be modified after initialisation (may be initialised at run time) |
| `constexpr` | variable | const, and initialised at compile time; usable in constant expressions |
| `constexpr` | function | *may* be evaluated at compile time |
| `consteval` | function | *must* be evaluated at compile time (an "immediate function") |
| `constinit` | static/thread variable | initialised at compile time, **not** const |

`constinit` solves the static initialisation order fiasco without making the global immutable ([language core](01-language-core.md)): `constinit int g_launches = 0;` is zero-initialised before any code runs, and it's an error if the initialiser isn't a constant.

`consteval` is for things that must never cost run time or should be validated at build time: hashing string keys, building format strings, checking a configuration string.

```cpp
consteval std::uint32_t fnv1a(std::string_view s) { ... }
switch (hash(op_name)) { case fnv1a("matmul"): ...; case fnv1a("conv2d"): ...; }  // switch on strings
```

### 3. `if consteval` and `std::is_constant_evaluated()`

Sometimes the best compile-time algorithm differs from the best run-time one (a run-time intrinsic isn't usable in constant evaluation):

```cpp
constexpr double my_sqrt(double x) {
  if consteval { /* portable Newton iteration */ }
  else         { return std::sqrt(x); }        // hardware sqrtsd at run time
}
```

`if consteval` (C++23) replaces `if (std::is_constant_evaluated())` (C++20), which is easy to misuse: written as `if constexpr (std::is_constant_evaluated())` it's always true.

### 4. `static_assert`

```cpp
template <int TM, int TN, int TK>
struct TileConfig {
  static constexpr int bytes = TM * TK * 2 + TK * TN * 2 + TM * TN * 4;   // bf16 A, B; fp32 C
  static_assert(bytes <= 32 * 1024, "tile set exceeds 32 KB local memory");
  static_assert(TM % 4 == 0 && TN % 4 == 0, "tiles must be multiples of the vector width");
};
static_assert(sizeof(TileDesc) == 32);                 // layout pinned
static_assert(std::is_trivially_copyable_v<TileDesc>); // memcpy-able
```

The message is optional since C++17; C++26 allows a computed message (`static_assert(cond, std::format(...))`-style, from any constant expression producing a string).

### 5. Compile-time tables

Generate a lookup table with ordinary code and store it in read-only data:

```cpp
constexpr auto make_popcount_table() {
  std::array<std::uint8_t, 256> t{};
  for (int i = 0; i < 256; ++i) { int c = 0; for (int b = i; b; b >>= 1) c += b & 1; t[i] = c; }
  return t;
}
constexpr auto kPopcount = make_popcount_table();   // in .rodata, zero start-up cost
```

Same pattern for CRC tables, exp/log approximation tables for activation functions, quantisation scale tables, swizzle/permutation patterns for data layouts, and instruction encodings.

### 6. Templates vs constexpr for metaprogramming

| Task | Old way (templates) | New way |
|---|---|---|
| compute a value | `Fact<10>::value` recursive specialisations | `constexpr` function |
| branch on a type | specialisation / SFINAE | `if constexpr`, concepts |
| loop over types | recursive variadic templates | fold expressions, `template for` (C++26) |
| inspect a type's members | impossible (macros, codegen) | reflection (C++26) |
| compute a type | still templates: `std::conditional_t`, traits | (reflection can produce types too) |

Rule: compute values with constexpr functions, compute types with templates/traits, and reserve template recursion for code you can't write any other way. Template recursion is also much slower to compile.

### 🔬 P2: Details for deep rounds

**Constant evaluation catches UB.** Signed overflow, out-of-bounds access, reading an uninitialised value, use-after-free and invalid pointer comparisons are all rejected during constant evaluation. Wrapping unit tests in `static_assert(test_parse())` gives a UB-checked test for constexpr code at zero run-time cost. Note that the compiler only reports UB on paths it actually evaluates.

**When the optimiser folds and when it can't.** At `-O2`, compilers often fold constexpr calls with constant arguments even when not required, but they're not obliged to, and large evaluations hit limits (`-fconstexpr-steps`, `-fconstexpr-ops-limit`, `-fconstexpr-loop-limit`). If you need the guarantee, assign to a `constexpr` variable or use `consteval`.

**Build-time cost.** The constant evaluator is an interpreter, roughly 100–1000× slower than native code. A 1 M-entry table built in a header recomputes in every TU that includes it. Put heavy tables in one .cpp, or generate them with a build-time tool and `#embed` (C++26) the result.

**Non-transient allocation.** C++20 forbids memory allocated during constant evaluation from surviving into run time (that's why `constexpr std::vector v = ...;` fails). C++26's `std::define_static_array` / `define_static_string` promote a compile-time range into static storage, which reflection code uses to iterate members.

**Specialising on run-time values.** A JIT (Triton, a runtime compiler for an NPU) achieves the same effect as templates at run time: it treats a run-time value (a shape) as a compile-time constant and compiles a specialised kernel. Ahead-of-time code has to enumerate the specialisations as template instantiations instead.

## In my work

AIE and other VLIW kernels are templated on tile sizes and vector widths so the compiler can schedule fully unrolled loops with software pipelining; a run-time loop bound blocks most of that. `static_assert`s on local-memory budgets (A + B + C tiles, double-buffered, must fit in a core's data memory) catch a bad tiling change at build time instead of as a hang or corruption on the device. Op names, layouts and dtype combinations map to kernels through compile-time tables rather than run-time string compares.

Prompt: which constraints of an NPU kernel can be checked at compile time (local memory, alignment, vector-width multiples), and which only when the model's shapes are known (whether a tiling covers the tensor)?

## Across the industry

| Language / system | Compile-time mechanism |
|---|---|
| C++ | `constexpr`/`consteval`, templates, reflection (C++26) |
| Rust | `const fn`, const generics, procedural macros |
| Zig | `comptime`: any code can run at compile time |
| Triton | `tl.constexpr` parameters: kernels JIT-specialised per value |
| CUDA C++ | templates on block sizes; `constexpr` usable in device code |
| JAX / XLA | shapes are static at trace time; a new shape triggers recompilation |

## Gotchas

- `constexpr` on a function doesn't force compile-time evaluation.
- `if constexpr (std::is_constant_evaluated())` is always true; use `if consteval` or plain `if`.
- `constexpr` on a variable implies `const`; `constinit` doesn't.
- A `constexpr std::vector` variable doesn't compile; return a `std::array` instead.
- Calling a non-constexpr function on any path that's actually evaluated at compile time is an error (paths not taken are fine).
- Heavy compile-time computation in headers slows every TU; measure with `-ftime-trace`.

## Lab

[`labs/cpp/09_compile_time.cpp`](../labs/cpp/09_compile_time.cpp) computes factorials three ways, uses `std::vector`/`std::string` inside constant evaluation, switches on `consteval` string hashes, compares `if consteval` and run-time `sqrt`, builds a popcount table, checks a `constinit` global and a tile budget.

Try:
1. Uncomment `TileConfig<64, 64, 128>{};` and read the error.
2. Add `static_assert(fact14(13) > 0);`. What does the compiler say? (13! overflows a 32-bit `int`.)
3. Make `kPopcount` `const` instead of `constexpr` and look at the assembly: is the table still in `.rodata`, or built at start-up?

## Recall
- Q:: Does a constexpr function always run at compile time? ;; A:: No: only when used where a constant is required (or the optimiser folds it); with run-time arguments it's a normal call.
- Q:: constexpr vs consteval? ;; A:: constexpr may run at compile or run time; consteval must run at compile time.
- Q:: Is a constinit variable const? ;; A:: No: it's guaranteed compile-time initialised but stays mutable.
- Q:: What changed for constexpr in C++14? ;; A:: Loops, local variables, multiple statements and mutation became allowed (C++11 allowed one return).
- Q:: What did C++20 add to constexpr? ;; A:: new/delete (freed before the end), std::vector and std::string, virtual calls, try blocks, dynamic_cast, consteval, constinit.
- Q:: Why can't you declare `constexpr std::vector<int> v{1,2,3};`? ;; A:: Memory allocated during constant evaluation must be freed before it ends; copy the result into a std::array.
- Q:: What does `if consteval` do? ;; A:: (C++23) Takes one branch during constant evaluation and the other at run time, e.g. a portable algorithm vs a hardware intrinsic.
- Q:: Why does UB in constexpr evaluation help testing? ;; A:: The compiler must reject UB during constant evaluation, so static_assert on a constexpr function checks its logic for UB.
- Q:: Give three kernel uses of compile-time constants. ;; A:: Tile sizes and unroll factors (full unrolling, registers), vector widths (instruction selection), static_assert on local-memory budgets and alignment.

## You can now…
- [ ] Explain what each standard allowed in constexpr functions
- [ ] Choose between const, constexpr, consteval and constinit
- [ ] Use if consteval correctly and avoid the is_constant_evaluated trap
- [ ] Build compile-time lookup tables and string hashes
- [ ] Template a kernel on compile-time tile sizes with static_assert budget checks

## References
- cppreference: constexpr specifier, consteval, constinit, if statement (if consteval)
- J. Turner, B. Deane, "constexpr ALL the Things!" (CppCon 2017)
- P2996 (reflection), P3491 (define_static_array)
