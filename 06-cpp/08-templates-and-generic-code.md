---
title: "Templates and generic code"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Templates and generic code

> **Prereqs:** [value categories and move](04-value-categories-and-move.md), [lambdas](07-lambdas.md) · **Home of:** template argument deduction, instantiation, specialisation, two-phase lookup, SFINAE → `if constexpr` → concepts → reflection, variadic templates and folds, type traits, CRTP, CTAD, NTTPs · **Used by:** [compile-time programming](09-compile-time-programming.md), [STL internals](12-stl-internals.md), [idioms](15-idioms.md), [vectorisation and registers](../15-kernels-hpc/03-vectorization-and-registers.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A template is a recipe; the compiler **instantiates** a separate function or class for each set of template arguments it sees used. That's why template definitions live in headers, why they're as fast as hand-written code (everything is known and inlinable), and why they cost compile time and binary size.
- Deduction: `f(T x)` decays and drops const/references; `f(T& x)` keeps const; `f(T&& x)` is a forwarding reference. **No implicit conversions** happen during deduction.
- Constraining templates evolved: **SFINAE** (`enable_if`, C++11) → **`if constexpr`** (C++17, branch inside one function) → **concepts** (C++20, named requirements, readable errors, overloading by constraints, more-constrained wins) → **static reflection** (C++26, inspect and generate code from types).
- **Two-phase lookup:** inside a template, names that depend on `T` are looked up at instantiation. Members of a dependent base need `this->`; dependent types need `typename`; dependent member templates need `.template`.
- **CRTP** (`struct D : Base<D>`) gives static polymorphism: the base calls derived functions via `static_cast<D&>(*this)` with no vtable and full inlining.

**Must-know rules**
- Function templates can be fully specialised but **not partially**; overload instead. Specialisations don't take part in overload resolution, only the primary templates do.
- Concept subsumption only works through named concepts: `signed_integral` beats `integral` because its definition includes `integral`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why must templates usually be defined in headers?* — Instantiation happens in each TU that uses the template with concrete arguments, so the full definition must be visible there. Alternatives: explicit instantiation in one .cpp for a fixed set of types (`template class Matrix<float>;`) plus `extern template` declarations to stop other TUs instantiating them.
2. *SFINAE vs if constexpr vs concepts?* — SFINAE removes overloads whose signatures fail to substitute (works since C++98, cryptic). `if constexpr` picks a branch inside one function; discarded branches aren't instantiated. Concepts constrain declarations with named requirements: errors say which requirement failed, and overload resolution prefers the more constrained candidate.
3. *What is CRTP and when would you use it over virtual functions?* — `class Derived : public Base<Derived>`; the base knows the derived type at compile time and calls `static_cast<Derived*>(this)->impl()`. Use it when the set of types is known at compile time and dispatch is in a hot path: kernels and policies, mixins (counters, comparison operators), expression templates. You lose run-time polymorphism (no `vector<Base*>` of mixed types).

</details>
<!-- p0:end -->

---

## Why it exists

Kernels, containers and algorithms should be written once and work for `float`, `bf16`, `int8_t`, any tile size and any container, without paying for that generality at run time. Virtual functions and `void*` give generality with indirection, no inlining and no type safety. Templates generate specialised code per type at compile time, so `std::sort<float*>` and a micro-kernel templated on its tile size are as fast as hand-written versions. The price is complexity: deduction rules, lookup rules, error messages and build times. The language has spent 25 years making templates easier to constrain and debug, from SFINAE tricks to concepts to reflection.

## Mental model

A template is a stencil, and instantiation is stamping it out:

```
 template <class T, int N> T dot(const T* a, const T* b);     ← the stencil (checked only partly)
          │
          ├── dot<float, 64>   → compiled function #1   (N known: loop fully unrolled)
          ├── dot<bf16, 64>    → compiled function #2
          └── dot<int8_t, 32>  → compiled function #3   (each is a separate symbol, merged by the linker if repeated)
```

Two times matter: **definition time** (the stencil is parsed; non-dependent names are checked) and **instantiation time** (the arguments are substituted; everything else is checked).

**Where the analogy breaks:** a stencil can inspect what it's stamping (`if constexpr`, traits, concepts, reflection) and choose different shapes per type, so templates are a compile-time programming language, not just copy-paste.

## Core concepts

### 1. Function templates and argument deduction

```cpp
template <class T> void by_value(T x);      // T: decayed type
template <class T> void by_ref(T& x);       // T keeps const
template <class T> void fwd(T&& x);         // forwarding reference
const int ci = 1; int arr[4];
by_value(ci);    // T = int         (top-level const dropped)
by_value(arr);   // T = int*        (array decays)
by_ref(ci);      // T = const int   (x is const int&)
by_ref(arr);     // T = int[4]      (x is int(&)[4]: size kept)
fwd(ci);         // T = const int&  (lvalue)
fwd(1);          // T = int         (rvalue)
```

- **No conversions during deduction:** `template <class T> T max(T, T); max(1, 2.0);` fails (T can't be both int and double). Write `max<double>(1, 2.0)` or use two parameters.
- Template arguments can be given explicitly, partially (`cast<float>(x)`), or defaulted.
- Braced lists don't deduce: `f({1, 2})` fails for `template <class T> void f(T)`, but works for `f(std::initializer_list<T>)`.

### 2. Class templates, CTAD and member instantiation

```cpp
template <class T, std::size_t N> struct Tile { std::array<T, N * N> data; T& at(int r, int c); };
Tile<float, 16> t;
std::vector v{1, 2, 3};        // CTAD (C++17): std::vector<int>
std::pair p{1, 2.5};           // std::pair<int, double>
```

Member functions of a class template are instantiated **only if used**, so `std::vector<T>` works with types that lack `operator<` as long as you never sort it. **Class template argument deduction** (CTAD) deduces from constructor arguments; user-written **deduction guides** (`template <class T> Pair(T, T) -> Pair<T>;`) fix cases the constructors can't express. Aggregates get CTAD automatically since C++20.

### 3. The instantiation model

- Each TU that uses `dot<float, 64>` instantiates it. The compiler emits it as a "weak"/COMDAT symbol, and the linker keeps one copy. This is why templates are an ODR exemption and why every definition must be identical ([language core](01-language-core.md)).
- **Explicit instantiation definition** in one .cpp: `template float dot<float, 64>(const float*, const float*);`. **Explicit instantiation declaration** in the header: `extern template float dot<float, 64>(...);` stops other TUs from instantiating it. Together they move a heavy template out of every TU (compile time) or let you keep the definition out of the header for a fixed set of types.
- **Code bloat:** each distinct argument set is new machine code. `Tile<float,16>`, `Tile<float,32>`, `Tile<bf16,16>`… multiply. Factor type-independent code into a non-template base or helper ("thin template" idiom), and limit the number of combinations you instantiate.

### 4. Specialisation and overloading

```cpp
template <class T> struct is_ptr : std::false_type {};            // primary
template <class T> struct is_ptr<T*> : std::true_type {};         // partial specialisation
template <> struct is_ptr<std::nullptr_t> : std::true_type {};    // full (explicit) specialisation
```

- Class templates: full and partial specialisation. The most specialised matching partial specialisation wins.
- Function templates: **full specialisation only**; and specialisations are ignored by overload resolution (it picks a primary template first, then looks for a specialisation of that one). This surprises people, so the rule is: **overload function templates, don't specialise them.**

```cpp
template <class T> const char* kind(T)  { return "generic"; }
template <class T> const char* kind(T*) { return "pointer overload"; }   // overload: more specialised
template <> const char* kind<int>(int)  { return "int specialisation"; }
kind(1.0);  kind(&i);  kind(1);   // generic, pointer overload, int specialisation
```

### 5. Non-type template parameters

Template parameters can be values: integers and enums (`template <int TM>`), pointers, and since C++20 floating-point values and literal class types. `auto` deduces the type (`template <auto N>`). Kernels use them for sizes known at compile time:

```cpp
template <FixedString Name> struct Counter { ... };   // C++20: a string as a template argument
Counter<"dma_bytes"> c;
```

### 6. Two-phase lookup and dependent names

```cpp
template <class T> struct Child : Base<T> {
  int get() { return this->base_value; }               // 1. members of a dependent base: this->
  typename Base<T>::value_type make();                 // 2. dependent type: typename
  void call(Getter<T>& g) { g.template get<0>(); }     // 3. dependent member template: .template
};
```

1. At definition time, the compiler doesn't look inside `Base<T>` (it could be specialised to anything), so an unqualified `base_value` is "not declared". `this->` or `Base<T>::` makes it dependent and defers lookup.
2. `Base<T>::value_type` could be a value or a type; the compiler assumes a value unless you write `typename` (C++20 relaxed this in many contexts, like return types and aliases).
3. Without `.template`, `g.get < 0 > ()` parses as comparisons.

MSVC historically didn't implement two-phase lookup (`/permissive-` turns it on), so code that compiled there failed on GCC/Clang.

### 7. Constraining templates: SFINAE → `if constexpr` → concepts

**SFINAE** ("substitution failure is not an error"): if substituting template arguments into a function template's *signature* fails, that candidate is silently removed from the overload set.

```cpp
template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
const char* describe(T) { return "integral"; }
template <class T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
const char* describe(T) { return "floating"; }
```

Works since C++98, but the intent is buried and errors are pages of "no matching function". Only failures in the *immediate context* (the declaration) count; an error inside the body is a hard error.

**`if constexpr`** (C++17) chooses at compile time inside one function; the discarded branch isn't instantiated, so it can use operations the type doesn't have:

```cpp
template <class T> const char* describe(T) {
  if constexpr (std::is_integral_v<T>) return "integral";
  else if constexpr (std::is_floating_point_v<T>) return "floating";
  else return "other";
}
```

**Concepts** (C++20) are named compile-time predicates on types, used to constrain declarations:

```cpp
template <class C>
concept Sized = requires(const C& c) {          // requires-expression
  { c.size() } -> std::convertible_to<std::size_t>;   // compound requirement: valid + type
  typename C::value_type;                       // type requirement
};

template <Sized C> std::size_t count(const C& c);            // constrained parameter
template <class T> requires std::integral<T> T gcd(T, T);    // requires-clause
auto twice(std::floating_point auto x) { return 2 * x; }     // abbreviated template
```

Standard concepts: `same_as`, `convertible_to`, `integral`, `signed_integral`, `floating_point`, `copyable`, `movable`, `invocable<F, Args...>`, `predicate`, `equality_comparable`, `totally_ordered`, and the iterator/range concepts (`random_access_iterator`, `ranges::contiguous_range`).

**Subsumption:** when two constrained overloads both match, the one whose constraints *imply* the other's wins. `template <std::signed_integral T>` beats `template <std::integral T>` for `int` because `signed_integral` is defined as `integral<T> && is_signed_v<T>`. This works only by expanding named concepts into their atomic constraints; two different raw `requires` expressions that happen to say the same thing don't subsume each other.

| | SFINAE | `if constexpr` | concepts |
|---|---|---|---|
| Standard | C++98/11 | C++17 | C++20 |
| Where | declarations | inside a body | declarations |
| Overloading | yes, by elimination | no (one function) | yes, with subsumption ranking |
| Error messages | very poor | ok | good: names the failed requirement |
| Use today | legacy code, C++17 libraries | type-dependent steps in one algorithm | constraining any template interface |

### 8. Variadic templates and folds

```cpp
template <class... Ts> auto sum(Ts... xs) { return (xs + ... + 0); }      // binary right fold
template <class... Ts> bool all_positive(Ts... xs) { return ((xs > 0) && ...); }
template <class... Args> void log(const Args&... args) { ((std::cout << args << ' '), ...); }
sizeof...(Ts);   // number of elements in the pack
```

- A pack expands with `...` after a **pattern**: `f(std::forward<Args>(args)...)` expands to `f(std::forward<A1>(a1), std::forward<A2>(a2), ...)`.
- Fold expressions (C++17) replace recursive templates for reductions over a pack; an empty pack is allowed only with an initial value or for `&&`, `||` and `,`.
- `std::index_sequence<0, 1, ..., N-1>` turns a count into a pack, used to unpack tuples and arrays: `[&]<std::size_t... I>(std::index_sequence<I...>) { return f(std::get<I>(t)...); }(std::make_index_sequence<N>{})`.

### 9. Type traits

`<type_traits>` is a library of compile-time functions on types, implemented with specialisation:

| Kind | Examples |
|---|---|
| queries (`_v` gives a `bool`) | `is_integral_v`, `is_same_v<A,B>`, `is_trivially_copyable_v`, `is_base_of_v`, `is_invocable_v` |
| transforms (`_t` gives a type) | `remove_cvref_t`, `decay_t`, `make_signed_t`, `add_pointer_t`, `underlying_type_t` |
| selection | `conditional_t<cond, A, B>`, `common_type_t`, `enable_if_t` |
| results | `invoke_result_t<F, Args...>` |

Kernel libraries combine them to pick accumulator types: `using Acc = std::conditional_t<std::is_integral_v<T>, int32_t, float>;` (int8 inputs accumulate in int32, bf16 in float).

### 10. CRTP and static polymorphism

```cpp
template <class Derived>
struct KernelBase {
  int launches = 0;
  int run(int x) { ++launches; return static_cast<Derived&>(*this).compute(x); }
};
struct Doubler : KernelBase<Doubler> { int compute(int x) { return 2 * x; } };
```

The base's `run` adds shared behaviour (counting, timing, bounds checks) around the derived `compute`, which is called directly and inlined. No vptr: `sizeof(Doubler) == sizeof(int)`. Uses: mixins (add `operator!=` from `operator==`, add `clone()`), policy-based kernels, Eigen's expression templates, and LLVM's `RecursiveASTVisitor`/`InstVisitor`. Cost: no run-time heterogeneity, and every `Derived` is a separate instantiation of the base. C++23's deducing `this` (`template <class Self> int run(this Self& self, int x)`) gives the same pattern without making the base a template.

### 11. Static reflection (C++26)

C++26 adds compile-time reflection: `^^T` produces a `std::meta::info` value describing an entity, `std::meta` functions query it (members, names, types), and splicers `[: r :]` turn it back into code. Combined with expansion statements (`template for`), the classic "enum to string" becomes:

```cpp
template <class E> requires std::is_enum_v<E>
constexpr std::string_view to_string(E value) {
  template for (constexpr auto e : std::define_static_array(std::meta::enumerators_of(^^E)))
    if (value == [:e:]) return std::meta::identifier_of(e);
  return "<unknown>";
}
```

This replaces macros and code generators for serialisation, bindings, op registration and printing. Compiler support is arriving through 2026 *(verify: GCC and Clang versions with `-freflection`)*.

### 12. Costs and how to control them

| Cost | Mitigation |
|---|---|
| Compile time | `extern template`, fewer instantiations, concepts instead of deep SFINAE, `if constexpr` instead of recursive templates, precompiled headers / modules; profile with Clang `-ftime-trace` |
| Binary size | thin templates (move type-independent code out), type erasure at API boundaries, `-ffunction-sections -Wl,--gc-sections`, identical code folding (`--icf=all`) |
| Error messages | concepts, `static_assert` with messages near the top of the template |
| Readability | named concepts, aliases (`using Acc = ...`), fewer clever tricks |

### Running example: a micro-kernel templated on tile sizes

```cpp
template <int TM, int TN, int TK>
void micro_gemm(const float* A, const float* B, float* C, int lda, int ldb, int ldc) {
  static_assert(TM * TN <= 64, "accumulator tile must fit in registers");
  float acc[TM][TN] = {};                    // sizes known → fully unrolled, kept in registers
  for (int k = 0; k < TK; ++k)
    for (int i = 0; i < TM; ++i)
      for (int j = 0; j < TN; ++j) acc[i][j] += A[i * lda + k] * B[k * ldb + j];
  for (int i = 0; i < TM; ++i)
    for (int j = 0; j < TN; ++j) C[i * ldc + j] += acc[i][j];
}
micro_gemm<4, 4, 8>(A, B, C, 8, 4, 4);
```

Because TM, TN and TK are template arguments, the compiler fully unrolls the inner loops, keeps `acc` in vector registers, and generates FMA sequences with constant offsets. The same function with run-time sizes would need loops, a stack array and bounds logic. A dispatcher picks the instantiation once per call (`switch (tile) { case 4: micro_gemm<4,4,8>(...); ... }`), and a `static_assert` rejects tilings that would spill. See [GEMM naive to peak](../15-kernels-hpc/12-gemm-naive-to-peak.md).

### 🔬 P2: Advanced template topics

**SFINAE's immediate context.** Substitution failure only removes a candidate if it happens in the function type, template parameter list or explicit specifier. `decltype(t.size())` in a trailing return type is SFINAE-friendly; calling `t.size()` in the body is a hard error. That's why pre-C++20 detection used `decltype` and `std::void_t`: `template <class T> struct has_size<T, std::void_t<decltype(std::declval<T>().size())>> : std::true_type {};`.

**Customisation points.** How does `std::ranges::begin(x)` find a user type's `begin`? Through a **customisation point object** (CPO, a "niebloid"): a constexpr function object that tries a member `begin()`, then an ADL `begin(x)`, with concepts checking each step. Because it's an object, not a function, ADL can't bypass it. The older pattern is `using std::swap; swap(a, b);`.

**Partial ordering of function templates.** "More specialised" is decided by synthesising unique types for one template's parameters and trying to deduce the other from them. `f(T*)` is more specialised than `f(T)` because `T*` deduces `T` but not vice versa.

**`if constexpr` only discards in templates.** Outside a template, both branches are fully checked. Inside, the discarded branch is not instantiated but must still parse, and a `static_assert(false)` in it was ill-formed until C++23 (P2593) made it work as expected.

**Expression templates.** `auto r = a + b * c;` with matrix types can return a lightweight expression object instead of a temporary matrix; assigning it to a matrix evaluates the whole expression in one fused loop. Eigen and Blaze do this. The trap: `auto` keeps the expression object, which references temporaries that die at the end of the statement.

**Type erasure as the bridge.** Templates give speed with compile-time types; type erasure (`std::function`, `std::any`, a hand-rolled concept/model pair) gives one run-time type for many concrete types ([idioms](15-idioms.md)). Large codebases use templates inside a component and type erasure at its boundaries to control build times and ABI.

## In my work

- **AIE kernel APIs** are templates over element type and vector width (`aie::vector<int8, 64>`, `aie::mmul<M, K, N, TypeA, TypeB>`): the shapes are template arguments so the compiler can map them to specific VLIW vector instructions and schedule fully unrolled loops. Each combination is a separate kernel binary, which is part of why kernel libraries ship a curated set of tile shapes.
- **MLIR** is built on CRTP: `class MyOp : public Op<MyOp, OpTrait::OneResult, ...>` mixes traits into ops at compile time, and `OpRewritePattern<MyOp>` gives typed access in rewrite patterns. TableGen generates much of that code, and C++ templates glue it together.
- **Dispatch from run-time to compile-time:** kernel launchers take run-time shapes and dtypes, then `switch` into a finite set of template instantiations; anything outside that set falls back to a generic (slower) path.

Prompts:
- When would you choose run-time parameters over template parameters for tile sizes in a kernel library? (Think code size, compile time, JIT vs AOT, autotuning.)
- How does `aie::mmul`'s template shape constrain which tilings are legal, and where is that checked?

## Across the industry

| Language | Generics model | Constraints |
|---|---|---|
| C++ | instantiation per type (monomorphisation) at compile time | concepts (C++20) |
| Rust | monomorphisation | traits, checked at definition |
| Java / C# | erasure (Java) / reified (C#), run-time | interfaces |
| Go | dictionaries + GC shapes | interfaces as constraints |
| Triton / JAX | specialisation on `constexpr` / static arguments, JIT compiled per shape | — |
| CUDA C++ / CUTLASS | heavy C++ templates over tile shapes and layouts (CuTe) | concepts in newer versions |

Rust's traits are checked when the generic is defined, so errors appear at the definition, not at each use; C++ concepts check the *interface* but not the body (a constrained template can still use operations its concept doesn't require).

## Gotchas

- Unqualified names from a dependent base: "not declared in this scope". Use `this->`.
- Missing `typename` / `.template` for dependent names.
- Specialising a function template instead of overloading.
- Template definitions in a .cpp without explicit instantiation: "undefined reference" at link time.
- `max(1, 2.0)` fails deduction: no conversions.
- `auto` capturing an expression-template object that references dead temporaries.
- Instantiation explosion: N dtypes × M tile sizes × K layouts compile slowly and bloat binaries.
- A concept checks syntax, not semantics: `std::totally_ordered<float>` holds even though NaN breaks ordering.

## Lab

[`labs/cpp/08_templates.cpp`](../labs/cpp/08_templates.cpp) checks overloading vs specialisation, partial specialisation, the same dispatch written three ways (SFINAE, `if constexpr`, concepts), a custom `Sized` concept and subsumption, folds, CRTP without a vptr, two-phase lookup, template template parameters, CTAD, a string NTTP, and the templated micro-kernel.

Try:
1. Remove `this->` in `Child::get` and read the error. Then remove `typename`.
2. Add `template <class T> requires std::integral<T> && (sizeof(T) == 4) const char* rank(T);` and call `rank(1)`. Ambiguous or not? Why?
3. Compile the micro-kernel at `-O3` on Compiler Explorer with `<4,4,8>` and with run-time sizes; compare the inner loop.

## Recall
- Q:: Why are templates usually defined in headers? ;; A:: Each TU instantiates the template with concrete arguments, so it needs the full definition; alternatively use explicit instantiation in one .cpp.
- Q:: What does `extern template` do? ;; A:: Declares that an instantiation exists elsewhere, so this TU doesn't instantiate it (saves compile time).
- Q:: `template <class T> void f(T x); const int ci = 1; f(ci);` — what is T? ;; A:: int: by-value deduction drops top-level const (and references; arrays decay).
- Q:: Can function templates be partially specialised? ;; A:: No; overload them instead. Full specialisations exist but don't participate in overload resolution.
- Q:: What is SFINAE? ;; A:: Substitution failure is not an error: a candidate whose signature fails to substitute is removed from the overload set instead of causing an error.
- Q:: What problem does if constexpr solve? ;; A:: Compile-time branching inside one function template; the discarded branch isn't instantiated, so it may use operations the type lacks.
- Q:: Why does `template <std::signed_integral T>` win over `template <std::integral T>` for int? ;; A:: Subsumption: signed_integral is defined in terms of integral, so its constraints imply the other's and it's more constrained.
- Q:: Why write this->x in a class template deriving from Base<T>? ;; A:: Two-phase lookup doesn't search dependent bases at definition time; this-> makes the name dependent so it's looked up at instantiation.
- Q:: When do you need the typename keyword? ;; A:: Before a dependent qualified name that is a type, e.g. typename Base<T>::value_type.
- Q:: What does `(xs + ... + 0)` do? ;; A:: A binary fold: sums the parameter pack xs, giving 0 for an empty pack.
- Q:: What is CRTP and its main benefit? ;; A:: A class derives from a template instantiated with itself (D : Base<D>); the base calls derived functions statically, giving polymorphism without vtables and with inlining.
- Q:: What does C++26 reflection add? ;; A:: ^^ to reflect an entity into a std::meta::info, std::meta queries (members, names), and [: :] splicers to turn reflections back into code, evaluated at compile time.
- Q:: Two ways to cut template compile time and code size? ;; A:: Explicit instantiation + extern template; thin templates (move type-independent code out); fewer instantiations; type erasure at boundaries; -ftime-trace to find hotspots.

## You can now…
- [ ] Predict template argument deduction for by-value, by-reference and forwarding parameters
- [ ] Explain instantiation, explicit instantiation and the code-size/compile-time costs
- [ ] Choose between overloading, full and partial specialisation
- [ ] Fix two-phase lookup errors with this->, typename and .template
- [ ] Write the same constraint with SFINAE, if constexpr and a concept, and explain subsumption
- [ ] Write variadic templates with folds and index_sequence
- [ ] Implement CRTP and explain when it beats virtual functions
- [ ] Explain what C++26 reflection is for

## References
- D. Vandevoorde, N. Josuttis, D. Gregor, *C++ Templates: The Complete Guide* (2nd ed.)
- cppreference: Templates, Constraints and concepts, SFINAE, Fold expressions, Dependent names
- P2996 "Reflection for C++26"; A. Sutton, "Concepts" papers (P0734)
