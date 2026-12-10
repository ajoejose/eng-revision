---
title: "Language core"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Language core

> **Prereqs:** [C language](../01-foundations/03-c-language.md), [compiling and linking](../01-foundations/04-compile-and-link.md) · **Home of:** declarations, initialisation, type deduction, conversions, casts, lifetime, linkage and the ODR, overload resolution basics · **Used by:** every C++ page

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Every name has three properties: a **type** (including const and reference-ness), a **lifetime** (storage duration) and a **visibility** (scope and linkage). Most C++ bugs are a mistake about one of these.
- A **reference** is an alias bound once at initialisation; a pointer is an object holding an address. Binding `const T&` or `T&&` to a temporary extends the temporary's life, but only for a local reference, not through returns, member calls or constructor initialisers.
- **`auto` drops references and top-level const**; `auto&` and `const auto&` keep them; `decltype(auto)` keeps exactly. `decltype(x)` is the declared type, `decltype((x))` is `T&`.
- Braces forbid narrowing and prefer `initializer_list` constructors: `vector<int>(3, 1)` is three ones, `vector<int>{3, 1}` is two elements.
- **ODR:** one definition per program for non-inline functions and variables; headers may only hold things that are allowed to repeat (types, templates, `inline` functions and variables).

**Must-know rules**
- Integer promotion: arithmetic on `char`/`short`/`uint8_t` happens in `int`. Mixed signed/unsigned of the same rank converts to unsigned: `-1 < 1u` is **false**.
- Overload ranking: exact match > promotion > standard conversion > user-defined conversion > `...`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Pointer vs reference?* — A reference must be initialised, can't be reseated, has no null state in valid code and no arithmetic; it's usually implemented as a pointer but has no address of its own you can take. A pointer is a separate object that can be null, reseated and incremented.
2. *What does `const auto& x = obj.get_name();` risk?* — If `get_name()` returns by value, the temporary is extended and it's fine. If it returns a reference into a temporary `obj` (e.g. `make().name()`), the reference dangles at the end of the statement: extension applies only to the temporary bound directly.
3. *Why does a function defined in a header give "multiple definition" link errors, and what are the fixes?* — Every .cpp that includes it gets its own definition, breaking the ODR. Mark it `inline` (one entity, may repeat), make it a template, or move the definition to one .cpp. `static` also links but gives each TU its own copy.

</details>
<!-- p0:end -->

---

## Why it exists

C++ inherits C's model of memory and separate compilation, then adds references, classes, overloading and templates. The rules on this page decide what a name refers to, when its object exists and which code can see it. They're short, but they explain a large share of real bugs: dangling references, surprise copies from `auto`, signed/unsigned comparisons, ODR violations that look like miscompiles, and the wrong overload being called. Interviewers use them as quick filters ("what does this print?") before going deeper.

## Mental model

Ask three questions about any name:

```
                 ┌──────────────────────────────────────────────────────────┐
  int const& r   │ TYPE       what it is, incl. const, &, && (read right→left)│
                 │ LIFETIME   automatic | static | thread | dynamic         │
                 │            + when the object's lifetime starts and ends   │
                 │ VISIBILITY scope (where the name works)                   │
                 │            linkage: external | internal | none            │
                 └──────────────────────────────────────────────────────────┘
```

Then a fourth for every expression: **what does the compiler pick?** (which overload, which conversion, which constructor).

**Where the model breaks:** templates add a second time of evaluation (definition vs instantiation), covered in [templates](08-templates-and-generic-code.md).

## Core concepts

### 1. Declarations and const

Read declarations right to left, starting from the name:

| Declaration | Meaning |
|---|---|
| `const int* p` / `int const* p` | pointer to const int: `*p = 1` is an error, `p = q` is fine |
| `int* const p` | const pointer to int: `*p = 1` is fine, `p = q` is an error |
| `const int* const p` | both |
| `int (*f)(double)` | pointer to function taking double, returning int |
| `int (&a)[4]` | reference to an array of 4 ints (keeps the size, unlike a pointer) |

**Top-level const** applies to the object itself (`int* const`); **low-level const** applies to what it points or refers to (`const int*`). Copying drops top-level const (you get a fresh object) but can never drop low-level const. That's exactly the rule `auto` and template deduction follow.

A `const` member function promises not to change the object's observable state; members marked `mutable` (caches, mutexes) are exempt. `constexpr` is different: it means "usable at compile time" ([compile-time programming](09-compile-time-programming.md)).

### 2. References vs pointers

```cpp
int a = 1, b = 2;
int& r = a;     // r is another name for a
r = b;          // assigns 2 to a; does NOT rebind r
int* p = &a;
p = &b;         // p now points at b
```

| | Reference | Pointer |
|---|---|---|
| Must be initialised | yes | no |
| Can be null | no (in valid code) | yes |
| Can be reseated | no | yes |
| Arithmetic | no | yes |
| Has its own address/size | not observable | yes |

Use references for "must exist, won't change what it refers to" parameters, pointers when null or reseating is meaningful. Neither expresses ownership; that's [smart pointers](05-smart-pointers-and-ownership.md).

### 3. Initialisation

| Form | Example | Notes |
|---|---|---|
| default | `int x;` `T t;` | scalars: indeterminate (reading is UB; C++26: erroneous behaviour) |
| value | `int x{};` `T t{};` | scalars zeroed; classes default-constructed |
| direct | `T t(a, b);` | considers all constructors, including `explicit` |
| copy | `T t = a;` | non-`explicit` constructors only |
| list | `T t{a, b};` | forbids narrowing; prefers `initializer_list` constructors |
| aggregate | `Point p{1, 2};` `Point p{.x = 1, .y = 2};` | designated initialisers C++20, in declaration order |

Two traps worth knowing cold:

```cpp
std::vector<int> v1(3, 1);   // {1, 1, 1}
std::vector<int> v2{3, 1};   // {3, 1}: initializer_list constructor wins
Widget w();                  // "most vexing parse": declares a function
Widget w{};                  // an object
int n = 3.7;                 // compiles, n == 3
int m{3.7};                  // error: narrowing
```

Static and thread-storage variables are **zero-initialised** before anything else, then constant-initialised if possible, then dynamically initialised.

### 4. Type deduction: `auto` and `decltype`

`auto` follows template argument deduction: it strips references and top-level const unless you write them back.

```cpp
const int ci = 1;  int x = 2;  int& rx = x;
auto a1 = ci;            // int
auto a2 = rx;            // int        (a copy!)
auto& a3 = ci;           // const int&
auto&& a4 = x;           // int&       (forwarding reference: lvalue → &)
auto&& a5 = 42;          // int&&
decltype(auto) a6 = rx;  // int&       (exact type of the expression)
auto il = {1};           // std::initializer_list<int>
```

`decltype(name)` gives the declared type of a variable. `decltype(expr)` for any other expression adds `&` for lvalues and `&&` for xvalues, so `decltype((x))` is `int&`. This matters in `decltype(auto)` return types: `return (member);` returns a reference to the member.

Rule of thumb in loops: `for (const auto& e : v)` to read, `for (auto& e : v)` to modify, `for (auto&& e : r)` in generic code (works with proxy references like `vector<bool>`).

### 5. Conversions

- **Integer promotion:** operands smaller than `int` (`char`, `short`, `uint8_t`, `bool`) become `int` before arithmetic. `uint8_t(200) + uint8_t(100)` is `int` 300; storing it back in `uint8_t` gives 44.
- **Usual arithmetic conversions:** if one operand is floating, both become the wider floating type. Otherwise, after promotion, the lower rank converts to the higher; if ranks tie and signedness differs, the **signed one converts to unsigned**. So `-1 < 1u` compares `4294967295 < 1`. Use `std::cmp_less` and friends (C++20) or keep sizes signed (`std::ssize`).
- **Narrowing** (double→int, int→char, out-of-range constants) is allowed with `=` and `()` but rejected inside `{}`.
- **Integer division** truncates toward zero; `%` takes the sign of the dividend: `7 / -2 == -3`, `7 % -2 == 1`.
- Unsigned arithmetic wraps modulo 2ⁿ; signed overflow is [undefined behaviour](14-undefined-behaviour-and-performance.md).

### 6. The four casts

| Cast | Does | Typical use | Risk |
|---|---|---|---|
| `static_cast<T>(e)` | conversions the compiler can check | numeric conversions, `void*` → `T*`, downcast when you *know* the type | unchecked downcast is UB if wrong |
| `dynamic_cast<T>(e)` | runtime-checked downcast/cross-cast on polymorphic types | "is this Base actually a Derived?" | needs RTTI; costs a type-graph walk |
| `const_cast<T>(e)` | adds/removes const or volatile | calling legacy APIs that forgot const | writing to an object *defined* const is UB |
| `reinterpret_cast<T>(e)` | reinterprets bits/pointers | pointer ↔ integer, MMIO addresses | accessing through the wrong type breaks [strict aliasing](14-undefined-behaviour-and-performance.md) |

A C-style cast `(T)e` tries `const_cast`, `static_cast`, then `reinterpret_cast` combinations until one compiles, so it can silently do something dangerous. For bit-level reinterpretation of values, use `std::bit_cast` (C++20) or `memcpy`.

### 7. Storage duration and lifetime

| Storage | Created | Destroyed | Examples |
|---|---|---|---|
| automatic | when the declaration runs | at end of scope, reverse order | locals, parameters |
| static | before `main` (namespace scope) or on first pass (function-local) | after `main` returns, reverse order of construction | globals, `static` locals, static members |
| thread | first use in each thread | thread exit | `thread_local` |
| dynamic | `new` / allocator | `delete` / allocator | heap objects |

An object's **lifetime** starts when its initialisation completes and ends when its destructor starts (or its storage is reused). Using it outside that window is UB, even if the memory is still there.

**Temporaries** die at the end of the full expression (the `;`), with one exception: binding a temporary (a prvalue) directly to a local `const T&` or `T&&` extends its life to the reference's scope.

| Code | Extended? |
|---|---|
| `const std::string& s = make_string();` | yes |
| `auto&& v = make_vector();` | yes |
| `const auto& n = make_obj().name();` (`name()` returns a reference) | **no**: `make_obj()` dies at `;` |
| `const T& r = std::move(T{});` | **no**: `std::move` returns a reference, not the temporary |
| `const T& f() { return T{}; }` | **no**: always dangles |
| `S(): ref(T{}) {}` (reference member) | **no**: ill-formed since CWG 1696 |
| `for (auto x : make().items())` | before C++23 **no**, the `make()` result died; C++23 (P2718) extends it |

**Function-local statics** are initialised the first time control passes through them, thread-safely since C++11 (the compiler emits a guard variable and a lock). Namespace-scope globals in different translation units are dynamically initialised in **unspecified order**: the *static initialisation order fiasco*. Fixes: wrap the global in a function returning a local static, or make it `constinit`/`constexpr` so it's initialised at compile time.

### 8. Translation units, linkage and the ODR

A **translation unit (TU)** is one .cpp after preprocessing. The linker joins TUs by symbol name ([compile and link](../01-foundations/04-compile-and-link.md)).

- **External linkage:** the name refers to the same entity in every TU (non-static functions, globals).
- **Internal linkage:** private to this TU: `static` at namespace scope, anything in an unnamed namespace, and namespace-scope `const`/`constexpr` variables (unlike C).
- **No linkage:** locals.

The **one definition rule** has two halves:
1. Non-inline functions and variables: exactly one definition in the whole program (zero is "undefined reference", two is "multiple definition").
2. Types, templates, `inline` functions and `inline` variables: may be defined in every TU that uses them, but every definition must be **token-for-token identical with the same meaning**. Breaking this is UB and usually undiagnosed.

| In a header | Result |
|---|---|
| `int f() { return 1; }` | multiple-definition link error once two .cpp files include it |
| `inline int f() { return 1; }` | fine: one entity |
| `static int f() { return 1; }` | links, but one copy per TU (code bloat, distinct addresses) |
| `int counter = 0;` | multiple definition |
| `extern int counter;` + one definition in a .cpp | the pre-C++17 way |
| `inline int counter = 0;` (C++17) | fine: one variable |
| `constexpr int kTile = 64;` | fine (internal linkage, one per TU) |
| `inline constexpr int kTile = 64;` | fine, and one address everywhere |
| class with members defined in the body | fine: implicitly inline |

`extern "C"` gives a function C linkage: no name mangling, so C code and `dlsym` can find it ([object model and ABI](06-object-model-and-abi.md)).

### 9. Namespaces and argument-dependent lookup

Namespaces prevent collisions. `using namespace std;` in a header pushes every `std` name into every includer; keep `using` directives in .cpp files or function scope.

**ADL** (Koenig lookup): for an unqualified function call, the compiler also searches the namespaces of the arguments' types. That's why `std::cout << x` finds `std::operator<<`, and why `swap(a, b)` after `using std::swap;` finds a type's own `swap`:

```cpp
template <class T> void reset(T& a, T& b) {
  using std::swap;   // fallback
  swap(a, b);        // ADL picks mylib::swap(Widget&, Widget&) if it exists
}
```

### 10. Overload resolution, briefly

For each candidate, the compiler ranks how each argument converts, then picks the candidate that is at least as good everywhere and strictly better somewhere. If none is, the call is ambiguous.

1. **Exact match** (including lvalue→rvalue, array→pointer, adding const)
2. **Promotion** (`char`/`short` → `int`, `float` → `double`)
3. **Standard conversion** (`int` → `long`, `int` → `double`, `Derived*` → `Base*`)
4. **User-defined conversion** (a converting constructor or conversion operator)
5. **Ellipsis** (`...`)

```cpp
void pick(int); void pick(long); void pick(double);
pick(1.0f);  // double: promotion beats conversion
pick('a');   // int: promotion
pick(1u);    // ambiguous: unsigned→int, →long and →double are all "conversion"
```

Use `nullptr`, not `NULL` or `0`: `NULL` is an integer and picks `f(int)` over `f(char*)`.

### 🔬 P2: Details that come up in deep rounds

**Erroneous behaviour (C++26).** Reading an uninitialised automatic variable is no longer UB: it's *erroneous*. The variable holds an implementation-chosen value, the compiler may diagnose it, and optimisers can't assume it doesn't happen. Opt back into the old behaviour for performance with `[[indeterminate]]`. GCC and Clang already offer `-ftrivial-auto-var-init=zero|pattern`, used by Linux and Chrome to kill a whole class of info leaks.

**ODR violations you can't see.** Two TUs compiled with different `#define`s (`-DNDEBUG` in one, not the other) that include a class whose layout depends on the macro produce two different definitions of the same type. The linker keeps one inline function and throws away the other; the program reads fields at the wrong offsets. Detect with `-flto -Wodr` (GCC) or ASan's `detect_odr_violation`, and avoid by keeping configuration macros out of headers' layouts.

**Lifetime extension through subobjects.** Extension also applies when binding to a data member of a temporary (`const int& r = make().field;` extends the whole temporary). It does not apply through any function call, including `std::move`, `std::forward` and getters. C++23's P2718 fixed the range-for case because it was such a common bug.

**`inline` really means "may repeat".** It was once an optimisation hint; today the compiler inlines based on its own heuristics, and `inline` mainly grants the ODR exemption. Use `__attribute__((always_inline))` / `[[gnu::always_inline]]` if you truly need it (kernel hot loops), and check the assembly.

**Hidden friends.** Defining an operator as a `friend` inside the class body makes it findable *only* by ADL. Overload sets stay small, compile times drop and implicit conversions can't hijack calls. Most modern libraries define `operator==` and `operator<<` this way.

## In my work

Compiler and kernel code is header-heavy (templates, MLIR's TableGen-generated headers, kernel libraries templated on tile sizes), so ODR and linkage matter daily:
- A helper function defined in a header without `inline` compiles fine until a second .cpp includes it, then fails at link time.
- Constants for tile sizes and buffer budgets belong in headers as `inline constexpr`, giving one definition with no linkage issues.
- Two targets built with different preprocessor flags (say, a debug-checks macro that adds a field to a descriptor struct) and linked into one binary is a silent ODR violation. It shows up as a "miscompile" that disappears when you add a print.
- Host code that talks to C APIs (driver libraries, `dlopen`ed plugins) uses `extern "C"` entry points so symbol names are stable.

Prompt: where in a host runtime would a static-initialisation-order problem bite (global registries of kernels or ops populated by static constructors in different libraries)? How does LLVM's `ManagedStatic`/registry pattern avoid it?

## Across the industry

| Rule | Typical bug | Defence |
|---|---|---|
| Lifetime extension | `const auto& s = make().name();` dangles | ASan (stack-use-after-scope), `-Wdangling-reference` (GCC 13) |
| `auto` copies | `auto x = big_vector[i];` copies an element you meant to modify | `auto&`, clang-tidy `performance-unnecessary-copy-initialization` |
| Signed/unsigned | `for (int i = 0; i < v.size() - 1; ++i)` with empty `v` → huge bound | `-Wsign-compare`, `std::ssize`, `std::cmp_less` |
| ODR | macro-dependent struct layout across TUs | `-Wodr` with LTO, ASan ODR checks |
| Linkage | header function without `inline` | `inline`, templates, or move to .cpp |
| Static init order | global registry used before it's constructed | function-local static, `constinit` |

## Gotchas

- `auto x = {1};` is `std::initializer_list<int>`; `auto x{1};` is `int` (since C++17).
- `Widget w();` declares a function. `Widget w(Gadget());` does too.
- `sizeof(arr)` inside a function taking `int arr[]` is the pointer size: arrays decay at the call. Pass `std::span` or a reference to an array.
- `const` at namespace scope gives internal linkage in C++ (and external in C).
- `char` may be signed or unsigned depending on the platform (signed on x86, unsigned on ARM Linux). Use `uint8_t`/`int8_t` for bytes.
- `v.size() - 1` is huge when `v` is empty.

## Lab

[`labs/cpp/01_language_core.cpp`](../labs/cpp/01_language_core.cpp) checks every deduction, conversion, lifetime and overload rule above at run time. Build it with the other labs:

```bash
cd labs && cmake -B build && cmake --build build && ctest --test-dir build -R cpp_01
```

Predict before running:
1. What does `pick(1u)` do with the three overloads above? (Uncomment it and read the error.)
2. Change `Holder h{make(8)};` to construct through a constructor taking `const Tracer&`. What does `Tracer::alive` show inside the block?
3. Print `sizeof(std::uint8_t(1) + std::uint8_t(1))`.

## Recall
- Q:: What does `const int& r = 5;` do? ;; A:: Creates a temporary int and binds r to it, extending the temporary's lifetime to r's scope.
- Q:: Type of `a` in `const int ci = 1; auto a = ci;`? ;; A:: int: auto drops top-level const (and references).
- Q:: `int x; decltype((x))` is what type? ;; A:: int&: a parenthesised lvalue expression gives T&.
- Q:: Size of `std::vector<int>{3, 1}` vs `std::vector<int>(3, 1)`? ;; A:: 2 vs 3: braces pick the initializer_list constructor.
- Q:: Is `-1 < 1u` true? ;; A:: No: -1 converts to unsigned (UINT_MAX). Use std::cmp_less for mixed-sign comparisons.
- Q:: Type and value of `uint8_t(200) + uint8_t(100)`? ;; A:: int, 300: integer promotion happens before the addition.
- Q:: Does `const auto& n = make_obj().name();` dangle if name() returns const std::string&? ;; A:: Yes: only the temporary bound directly is extended; make_obj()'s result dies at the semicolon.
- Q:: What is the static initialisation order fiasco and two fixes? ;; A:: Globals in different TUs initialise in unspecified order, so one may use another before it's constructed. Fix with a function-local static, or constinit/constexpr initialisation.
- Q:: What does `inline` mean today? ;; A:: The entity may be defined in several TUs (identically) and they all refer to one entity; it's not a request to inline.
- Q:: How do you give a function internal linkage? ;; A:: Put it in an unnamed namespace (or mark it static).
- Q:: Why is `pick(1u)` ambiguous with pick(int), pick(long), pick(double)? ;; A:: unsigned→int, unsigned→long and unsigned→double are all standard conversions of the same rank.
- Q:: When is writing through a pointer obtained by const_cast UB? ;; A:: When the object itself was defined const; removing const from a pointer to a non-const object is fine.
- Q:: What is ADL? ;; A:: Argument-dependent lookup: unqualified function calls also search the namespaces of the arguments' types.
- Q:: Result of `7 / -2` and `7 % -2` in C++? ;; A:: -3 and 1: division truncates toward zero and % takes the sign of the dividend.

## You can now…
- [ ] Read any const/pointer/reference/function-pointer declaration
- [ ] Predict what `auto`, `auto&&`, `decltype` and `decltype(auto)` deduce
- [ ] Pick the right initialisation form and explain the braces/initializer_list trap
- [ ] Explain lifetime extension and list four places it does not apply
- [ ] Predict integer promotions and signed/unsigned conversions
- [ ] Choose the right cast and explain what a C-style cast may do
- [ ] Diagnose ODR, linkage and static-initialisation-order problems
- [ ] Rank overload candidates and spot ambiguous calls

## References
- cppreference: Declarations, Initialization, Value categories, Object lifetime, Implicit conversions, Overload resolution, Definitions and ODR
- B. Stroustrup, *A Tour of C++* (3rd ed.), chapters 1–3
- S. Meyers, *Effective Modern C++*, items 1–6 (type deduction, auto)
