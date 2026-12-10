---
title: "Lambdas and functional style"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Lambdas and functional style

> **Prereqs:** [classes and RAII](03-classes-and-raii.md), [value categories and move](04-value-categories-and-move.md) · **Home of:** closures and captures, generic and template lambdas, `std::function` / `function_ref` / `move_only_function`, passing callables · **Used by:** [templates and generic code](08-templates-and-generic-code.md), [concurrency library](11-concurrency-library.md), [STL internals](12-stl-internals.md), [idioms](15-idioms.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A lambda is an **unnamed class** with an `operator()`; captures become its data members. Each lambda expression has its own unique type, and calling it is a normal (inlinable) member call.
- `[x]` copies x **when the lambda is created** (a snapshot); `[&x]` refers to x (dangles if the lambda outlives it). `[=]`/`[&]` capture whatever the body uses. `[this]` captures the pointer, `[*this]` (C++17) a copy of the object.
- `operator()` is `const` by default: by-value captures are read-only unless the lambda is `mutable` (which changes the lambda's copy, never the original).
- **Init-capture** (C++14) `[p = std::move(ptr)]` moves things in; **generic lambdas** (`auto` params, C++14) and **template lambdas** (`[]<class T>`, C++20) are templates.
- **`std::function`** type-erases any callable with a given signature: 32 bytes, an indirect call that blocks inlining, and a heap allocation for captures larger than its small buffer (16 bytes in libstdc++). Hot code takes callables as template parameters; non-owning callbacks use `function_ref`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does the compiler generate for `[k, &sum](int x) { sum += x * k; }`?* — A class with members `int k; int& sum;`, a constructor that initialises them, and `void operator()(int x) const { sum += x * k; }`. The lambda expression creates an object of that class.
2. *When is `[&]` dangerous?* — When the lambda outlives the scope: stored in a member or container, returned, or run on another thread or later (async callbacks, `std::thread` without join). Capture by value, or move ownership in with init-capture.
3. *When should you avoid std::function?* — In hot paths: it can allocate, it adds an indirect call and prevents inlining. Use a template parameter or `auto` parameter when the callable is used during the call; `function_ref` for a non-owning type-erased callback; `std::function`/`move_only_function` only when you must store it.

</details>
<!-- p0:end -->

---

## Why it exists

Algorithms (`sort`, `transform`), callbacks (completion handlers, pass hooks), thread entry points and visitors all need small pieces of code passed as values, often with some local state. Before C++11 that meant writing a named functor class away from where it's used. Lambdas generate that class inline, with the state captured from the surrounding scope, and because the call is a direct member call on a known type, the optimiser can inline it completely: `std::sort` with a lambda is typically faster than C's `qsort` with a function pointer.

## Mental model

```cpp
int k = 3, sum = 0;
auto f = [k, &sum](int x) { sum += x * k; };
// the compiler writes, roughly:
struct __lambda_7 {
  int k;          // by-value capture: a copy, taken now
  int& sum;       // by-reference capture: an alias
  void operator()(int x) const { sum += x * k; }   // const unless `mutable`
};
auto f = __lambda_7{k, sum};
```

`sizeof(f)` is the size of the captures (here an `int` and a reference, 16 bytes with padding); a captureless lambda is an empty class (`sizeof == 1`). The lab checks both and shows the hand-written class behaves identically.

**Where the model breaks:** captureless lambdas also get a conversion to a plain function pointer, and generic lambdas have a *template* `operator()`, so `[](auto x)` is really "a class with a member template".

## Core concepts

### 1. Captures

| Capture | Meaning |
|---|---|
| `[]` | nothing; convertible to a function pointer |
| `[x]` / `[&x]` | `x` by copy / by reference |
| `[=]` / `[&]` | default: copy / reference everything used in the body |
| `[=, &x]`, `[&, x]` | default plus exceptions |
| `[this]` | the `this` pointer: members are accessed through it (by reference, in effect) |
| `[*this]` | a copy of the whole object (C++17) |
| `[p = std::move(ptr)]` | init-capture: a new member initialised from any expression (C++14) |
| `[&r = x]` | init-capture by reference |
| `[...args]` / `[...xs = std::move(args)]` | pack capture (C++20) |

Rules worth knowing:
- By-value captures are **snapshots**: `int n = 1; auto f = [n]{ return n; }; n = 42; f()` returns 1.
- Globals and `static` locals aren't captured; the lambda just refers to them, so `[=]` doesn't copy them.
- `[=]` in a member function captured `this` implicitly before C++20 (so "by value" still pointed at the object); C++20 deprecates that, and you write `[=, this]` or `[=, *this]`.
- Structured bindings can be captured since C++20.

### 2. `mutable`, return types and attributes

`operator()` is `const`, so the body can't modify by-value captures. `mutable` removes the `const`: the lambda can now update **its own copy**, which persists across calls to that lambda object, and is copied along with it. The original variable never changes.

```cpp
int calls = 0;
auto counter = [calls]() mutable { return ++calls; };
counter(); counter(); counter();   // 1, 2, 3; `calls` outside is still 0
```

The return type is deduced from `return` statements (all must agree) or given with `-> T`. Lambdas can be `constexpr` (implicitly, when possible, since C++17), `consteval`, `noexcept`, and C++23 allows attributes and omitting `()` more often.

### 3. Generic and template lambdas

```cpp
auto add = [](auto a, auto b) { return a + b; };              // C++14: template operator()
auto first = []<class T>(const std::vector<T>& v) { return v.front(); };   // C++20: named T
auto fwd = [](auto&&... args) { return g(std::forward<decltype(args)>(args)...); };
```

`auto&&` parameters with `std::forward<decltype(x)>(x)` give perfect forwarding inside a lambda ([value categories](04-value-categories-and-move.md)). C++20's template parameter list is clearer when you need the type name or want to constrain it (`[]<std::integral T>(T x)`).

### 4. Recursion

A lambda can't name itself (its type isn't complete in its own body). Options:
- C++23 **deducing this**: `auto fib = [](this auto self, int n) -> int { return n < 2 ? n : self(n - 1) + self(n - 2); };` (GCC 14, Clang 18).
- Pass itself: `auto fib = [](auto self, int n) -> int { ... self(self, n - 1) ... }; fib(fib, 20);` (works everywhere; the lab uses it).
- `std::function<int(int)> fib = [&](int n) { ... fib(n - 1) ... };` (allocates, slower).

### 5. Passing and storing callables

| You need | Use | Cost |
|---|---|---|
| Call it during this function, hot path | `template <class F> void run(F&& f)` or `void run(auto&& f)` | zero: inlined |
| Call it during this function, not a template (compile-time or ABI reasons) | `function_ref<R(Args...)>` (C++26; `llvm::function_ref` today) | one pointer + indirect call, no allocation, non-owning |
| Store it, copyable | `std::function<R(Args...)>` | 32 B, may allocate, indirect call |
| Store it, move-only (captures a `unique_ptr`, a promise) | `std::move_only_function` (C++23) | like `std::function`, no copy requirement |
| C API callback | captureless lambda → function pointer, plus a `void* user_data` for state | indirect call |

`std::function` requires the callable to be copyable, so a lambda that captured a `unique_ptr` can't go in one; `move_only_function` fixes that. Its small-buffer optimisation stores small captures inline (16 bytes in libstdc++, larger in libc++ and MSVC): the lab shows a 4-byte capture causes no allocation and a 64-byte capture causes one.

```cpp
// C API with a void* context: route to a capturing lambda
template <class F> void for_each_device(F&& f) {
  c_enumerate_devices([](int id, void* ctx) { (*static_cast<F*>(ctx))(id); }, &f);
}
```

### 6. Common patterns

- **Immediately invoked lambda (IIFE)** to initialise a `const` variable with complex logic: `const auto table = [&] { std::vector<int> t; ...; return t; }();`
- **Comparators and predicates** for algorithms: `std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.cost < b.cost; });`
- **Scope guards**: a lambda run by an RAII object's destructor.
- **Overload sets for `std::visit`**: `template <class... Fs> struct overloaded : Fs... { using Fs::operator()...; };` combines several lambdas into one visitor ([modern library](13-modern-library.md)).
- **Thread and async bodies**: capture by value or move in; never `[&]` unless you join before the scope ends.

### 🔬 P2: Details for deep rounds

**Closure layout and copying.** A lambda capturing a large array by value copies it each time the lambda is copied, and algorithms take predicates by value (they may copy them). Capture big state by reference or via a pointer when the lambda doesn't outlive it, and use `std::ref(f)` to pass a stateful functor to an algorithm by reference.

**Lambdas in unevaluated contexts (C++20).** `decltype([]{})` is allowed, and stateless lambdas are default-constructible and assignable, so `std::set<int, decltype([](int a, int b) { return a > b; })>` works without passing a comparator object.

**Static `operator()` (C++23).** `[]() static { ... }` makes a captureless lambda's call operator static: no `this` to pass, slightly cheaper when it isn't inlined.

**Why lambdas beat function pointers in algorithms.** Each lambda has a unique type, so `std::sort<It, Lambda>` is a separate instantiation with the comparison inlined into the sort loop. A function pointer is the same type for every comparator, so unless the compiler can constant-propagate the pointer into the instantiation, every comparison is an indirect call.

**Dangling through coroutines and async.** A lambda that is itself a coroutine (`[&]() -> task<void> { co_await ...; }`) keeps using its captures after the first suspension, by which point the lambda object (and its by-value captures!) may be gone. Pass state as parameters instead; parameters are copied into the coroutine frame ([coroutines](16-coroutines-and-modules.md)).

## In my work

Compiler code is full of lambdas: MLIR's `op->walk([&](Operation* op) { ... })`, pattern-rewrite callbacks, `llvm::for_each`, `llvm::any_of`, diagnostic handlers. The LLVM rule matches the table above: `llvm::function_ref` for callbacks invoked during the call (walks, visitors), `std::function`/`unique_function` only when the callback is stored. On the runtime side, completion callbacks for asynchronous runs and DMA transfers are stored and called later on another thread, so they capture by value or move ownership in (often `shared_from_this()`, [smart pointers](05-smart-pointers-and-ownership.md)). Kernel code avoids `std::function` entirely; templated micro-kernels take functors (e.g. an epilogue: bias + ReLU) as template parameters so the epilogue is fused into the inner loop.

Prompt: why does an epilogue passed as `std::function<float(float)>` destroy the performance of a GEMM micro-kernel, while the same epilogue as a template functor costs nothing?

## Across the industry

| Language | Closure | Capture default |
|---|---|---|
| C++ | lambda, explicit capture list, unique type per lambda | none (you must say) |
| Python | `lambda` / nested `def` | by reference to the variable (late binding: the classic loop-variable bug) |
| Rust | closures (`Fn`, `FnMut`, `FnOnce` traits), `move` keyword | borrow, inferred from use |
| Java | lambdas | effectively-final locals only, by value |
| CUDA / SYCL | device lambdas (`__device__`, `[=]` in kernels) | must capture by value: host references are invalid on the device |

## Gotchas

- `[&]` in a lambda stored for later, returned, or run on another thread: dangling references.
- `[=]` in a member function before C++20 captured `this`, not a copy of the object.
- `[this]` in a callback that outlives the object; use `[self = shared_from_this()]` or `[*this]`.
- `mutable` state is per lambda *object*: copies of the lambda have independent counters.
- Each lambda has a distinct type: two identical lambdas aren't interchangeable without type erasure.
- `std::function` requires copyable callables; captured `unique_ptr`s need `move_only_function`.
- Lambdas passed to `std::sort`/`std::for_each` may be copied; don't rely on state in a by-value predicate (use `std::ref` or capture a reference).
- Calling an empty `std::function` throws `std::bad_function_call`.

## Lab

[`labs/cpp/07_lambdas.cpp`](../labs/cpp/07_lambdas.cpp) compares a lambda with its hand-written class, checks closure sizes and unique types, shows value snapshots, `mutable` copies, init-capture of a `unique_ptr`, `[this]` vs `[*this]`, generic and template lambdas, function-pointer conversion, recursion, and counts `std::function` heap allocations for small and large captures.

Predict before running:
1. `auto a = [x = 1]() mutable { return ++x; }; auto b = a; a(); a();` — what does `b()` return?
2. How many allocations for `std::function<int()> f = [s = std::string(100, 'x')] { return (int)s.size(); };`?
3. Change `std::sort`'s comparator to capture `comparisons` by value with `mutable`. What does `comparisons` print afterwards, and why?

## Recall
- Q:: What is a lambda under the hood? ;; A:: An object of a compiler-generated class whose data members are the captures and whose operator() (const by default) is the body.
- Q:: `int n = 1; auto f = [n] { return n; }; n = 42;` — what does f() return? ;; A:: 1: by-value captures are copied when the lambda is created.
- Q:: What does mutable do on a lambda? ;; A:: Removes const from operator() so the lambda can modify its own copies of by-value captures; the originals never change.
- Q:: How do you move a unique_ptr into a lambda? ;; A:: Init-capture: [p = std::move(ptr)] (C++14). The lambda becomes move-only.
- Q:: Difference between [this] and [*this]? ;; A:: [this] captures the pointer (dangles if the object dies); [*this] (C++17) copies the whole object into the closure.
- Q:: Can a capturing lambda convert to a function pointer? ;; A:: No, only captureless lambdas; for C callbacks pass state through a void* context.
- Q:: sizeof a captureless lambda, and of std::function in libstdc++? ;; A:: 1 (empty class); 32 bytes.
- Q:: When does std::function heap-allocate? ;; A:: When the callable doesn't fit its small buffer (16 bytes in libstdc++) or isn't suitable for local storage.
- Q:: Which callable-passing option for a hot loop, for a stored callback, and for a non-owning callback in a non-template API? ;; A:: Template/auto parameter; std::function (or move_only_function); function_ref.
- Q:: How can a lambda call itself recursively in C++23? ;; A:: Deducing this: [](this auto self, int n) { ... self(n - 1) ... }.
- Q:: Why is std::sort with a lambda usually faster than qsort? ;; A:: The lambda's unique type makes the comparison a known, inlinable call; qsort calls through a function pointer per comparison.

## You can now…
- [ ] Explain what the compiler generates for a lambda and predict its size
- [ ] Choose captures that can't dangle, including in async code
- [ ] Use mutable, init-capture, generic and template lambdas
- [ ] Choose between a template parameter, function_ref, std::function and move_only_function, and explain the costs
- [ ] Adapt a capturing lambda to a C callback API

## References
- cppreference: Lambda expressions, std::function, std::move_only_function
- S. Meyers, *Effective Modern C++*, items 31–34
- LLVM Programmer's Manual: "Passing functions and other callable objects" (function_ref)
