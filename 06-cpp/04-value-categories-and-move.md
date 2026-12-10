---
title: "Value categories and move semantics"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Value categories and move semantics

> **Prereqs:** [language core](01-language-core.md), [classes and RAII](03-classes-and-raii.md) · **Home of:** value categories, rvalue references, `std::move`/`std::forward`, forwarding references and reference collapsing, copy elision and return-value rules, ref-qualifiers · **Used by:** [smart pointers](05-smart-pointers-and-ownership.md), [templates](08-templates-and-generic-code.md), [STL internals](12-stl-internals.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Every expression has a **type** and a **value category**: **lvalue** (has identity: `x`, `*p`, `a[i]`), **prvalue** (a pure value that initialises something: `42`, `f()` returning by value, `T{}`), **xvalue** (an object with identity that you may steal from: `std::move(x)`). Rvalues = prvalues + xvalues.
- **`std::move` doesn't move.** It's `static_cast<T&&>`. A move happens only if overload resolution then picks a move constructor or move assignment; on a `const` object it silently picks the copy.
- **A named rvalue reference is an lvalue.** Inside `void f(T&& x)`, passing `x` on copies; you need `std::move(x)` (or `std::forward` in templates).
- `T&&` with deduced `T` (and `auto&&`) is a **forwarding reference**: it binds to anything, and `std::forward<T>(x)` passes it on with its original category. Without `forward`, every argument is copied.
- C++17 **guarantees copy elision** for prvalues (`return T{...};`, `T t = T{...};`): no copy or move constructor is called or even needed. Named return value optimisation (`return local;`) is allowed but not guaranteed; if it doesn't happen, the return moves. **`return std::move(local);` blocks NRVO.**

**Must-know rules**
- Reference collapsing: `& &`, `& &&`, `&& &` → `&`; only `&& &&` → `&&`.
- A move constructor must leave the source **valid but unspecified** (destructible and assignable), and should be `noexcept` or `std::vector` copies on growth.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does std::move actually do?* — Nothing at run time. It casts its argument to an rvalue reference (an xvalue) so that move overloads become viable. Whether anything moves depends on the overload chosen: a type without a move constructor, or a `const` object, gets copied.
2. *Write a `make_unique`-like factory that doesn't add copies.* — `template <class T, class... Args> std::unique_ptr<T> make(Args&&... args) { return std::unique_ptr<T>(new T(std::forward<Args>(args)...)); }` Forwarding references accept anything; `std::forward` restores each argument's category so rvalues are moved and lvalues copied exactly once.
3. *Why is `return std::move(local);` usually wrong?* — It turns the return expression into an xvalue, which disqualifies NRVO, so you get one move instead of zero. Plain `return local;` already moves implicitly when elision doesn't happen (and compilers warn: `-Wpessimizing-move`).

</details>
<!-- p0:end -->

---

## Why it exists

Before C++11, an object could only be copied. Returning a `std::vector` from a function, inserting a `std::string` into a container or growing a vector of strings all meant deep copies, unless the compiler happened to elide them. Programmers worked around it with output parameters and `swap` tricks. **Move semantics** let an object hand over its resources (a heap buffer, a file descriptor, a device handle) instead of duplicating them, which made value-oriented code fast and made move-only types like `unique_ptr` and `thread` possible. **Value categories** are the rules that decide when moving is allowed: you may steal only from objects that are about to disappear or that someone explicitly gave up. Interviewers use this topic to separate people who use C++ from people who understand it.

## Mental model

Moving house vs building a replica. Copying builds a new identical house; moving hands over the keys and leaves the old address standing but empty (still a valid address you can move someone else into later). You may take the keys only from people who are leaving anyway (temporaries) or who explicitly say they're done (`std::move`).

```
                    expression
                   /          \
             glvalue            rvalue
        (has identity)       (can be moved from)
           /       \           /        \
      lvalue        xvalue          prvalue
   x, *p, a[i],   std::move(x),   42, x + 1, f() by value,
   ++x, "lit",    static_cast<T&&>, T{}, x++, this
   f() returning  f() returning T&&,
   T&             member of an rvalue
```

**Where the analogy breaks:** `std::move` hands over nothing; it only gives permission. The move constructor does the work, and for a type with no move constructor (or with only an `int` inside) "moving" is just copying.

## Core concepts

### 1. Value categories

| Category | Has identity (an address you could take)? | Can be moved from? | Examples |
|---|---|---|---|
| lvalue | yes | no (not implicitly) | `x`, `*p`, `a[i]`, `++x`, `"literal"`, `f()` returning `T&`, **any named variable**, including one of type `T&&` |
| xvalue | yes | yes | `std::move(x)`, `static_cast<T&&>(x)`, `f()` returning `T&&`, `Counter{}.v` (member of an rvalue) |
| prvalue | no | yes (it materialises a temporary) | `42`, `x + 1`, `x++`, `f()` returning `T`, `T{}`, lambdas, `this` |

You can check any expression with `decltype((e))`: `T&` means lvalue, `T&&` means xvalue, plain `T` means prvalue. The lab does exactly this.

**The rule that trips everyone:** value category is a property of an *expression*, not of a variable's type. A variable declared `Counter&& r` has an rvalue-reference *type*, but the expression `r` is an lvalue because it has a name and you could use it again on the next line.

Since C++17, a prvalue isn't an object: it's a recipe for initialising one. It becomes an object ("temporary materialisation") only when it has to (binding to a reference, member access, being discarded). That's what makes guaranteed copy elision possible (section 5).

### 2. Rvalue references and move operations

`T&&` (with a concrete `T`) binds only to rvalues. Overloading on `const T&` vs `T&&` lets a function copy from lvalues and steal from rvalues:

```cpp
void push_back(const T& value);   // lvalue: copy
void push_back(T&& value);        // rvalue: move

std::vector<Counter> v;  v.reserve(3);
Counter t(3);
v.push_back(t);             // copy
v.push_back(std::move(t));  // move: t is now "valid but unspecified"
v.emplace_back(9);          // constructs in place from 9: no copy, no move
```

A move operation transfers resources and leaves the source in a **valid but unspecified** state: every invariant holds and the destructor works, but you mustn't assume a value. You may destroy it, assign to it, or call functions without preconditions (`clear()`, `size()`). Standard containers leave themselves empty in practice; `std::string` with a short value may keep it (small-string optimisation copies the bytes).

### 3. `std::move` and `std::forward`

```cpp
template <class T>
constexpr std::remove_reference_t<T>&& move(T&& t) noexcept {
  return static_cast<std::remove_reference_t<T>&&>(t);      // always an rvalue
}
template <class T>
constexpr T&& forward(std::remove_reference_t<T>& t) noexcept {
  return static_cast<T&&>(t);         // T = U& → U& (lvalue); T = U → U&& (rvalue)
}
```

- **`std::move(x)`**: "I'm done with x". Unconditional cast to rvalue.
- **`std::forward<T>(x)`**: "pass x on the way it came in". Conditional cast, only meaningful with a forwarding reference where `T` encodes the original category.

Three consequences, all in the lab:
- `std::move` on a `const` object yields `const T&&`, which can't bind to `T&&`, so the **copy** constructor is chosen. No error, no warning by default.
- Inside `void take(Counter&& c)`, `g = c;` copies (c is an lvalue); `g = std::move(c);` moves.
- After `std::move(a)` with nothing consuming it, `a` is untouched: `auto&& r = std::move(a);` moves nothing.

### 4. Forwarding references and reference collapsing

In `template <class T> void f(T&& x)`, `T&&` is a **forwarding reference** (Meyers called it a "universal reference"). Deduction encodes the argument's category in `T`:

| Argument | `T` deduced as | Parameter type `T&&` after collapsing |
|---|---|---|
| lvalue `Counter` | `Counter&` | `Counter& &&` → `Counter&` |
| rvalue `Counter` | `Counter` | `Counter&&` |
| const lvalue | `const Counter&` | `const Counter&` |

**Reference collapsing:** a reference to a reference collapses; any `&` wins. `& &` → `&`, `& &&` → `&`, `&& &` → `&`, `&& &&` → `&&`.

Then `std::forward<T>(x)` casts back to `T&&`, which is an lvalue reference for lvalue arguments and an rvalue reference for rvalue arguments. This is how `emplace_back`, `make_unique`, `std::thread`'s constructor and `std::invoke` pass arguments through unchanged:

```cpp
template <class T, class... Args>
std::unique_ptr<T> make(Args&&... args) {
  return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}
```

Not forwarding references (only rvalue references): `const T&&`, `std::vector<T>&&`, and `void push_back(T&&)` inside `vector<T>`, because `T` is already fixed by the class, not deduced by the call. `auto&&` is a forwarding reference (`for (auto&& e : range)`).

A greedy trap: an overload taking `T&&` beats a `const Widget&` overload for non-const lvalues (it deduces `Widget&`, an exact match without adding const). Don't overload on forwarding references; constrain them with concepts instead ([templates](08-templates-and-generic-code.md)).

### 5. Copy elision and return values

| Code | What happens (C++17 and later) |
|---|---|
| `T t = T(args);` | **guaranteed elision**: one construction, no copy/move constructor needed |
| `return T(args);` | **guaranteed elision** (the prvalue initialises the caller's object) |
| `T t = f();` with `f` returning `T` by value | guaranteed: `f`'s return object *is* `t` |
| `return local;` | **NRVO** allowed, not required; GCC/Clang do it when there's one named return object. If not elided, **implicit move** |
| `return param;` (by-value parameter) | no NRVO possible (the caller built it); implicit move |
| `return std::move(local);` | NRVO disqualified: **one move**. Warning: `-Wpessimizing-move` |
| `return cond ? x : y;` | the expression is an lvalue, not a name: **copy** (write two returns instead) |
| `return member_;` | copy (members aren't eligible for implicit move) |
| `return rref_param;` (`T&&` parameter) | implicit move since C++20 |

Guaranteed elision means a type can be returned by value even if it's neither copyable nor movable:

```cpp
struct Pinned { Pinned(int); Pinned(const Pinned&) = delete; Pinned(Pinned&&) = delete; };
Pinned make_pinned() { return Pinned(42); }   // OK since C++17
Pinned p = make_pinned();                     // OK
```

The lab prints the measured counts: `return local` 0 moves, `return std::move(local)` 1, by-value parameter 1, ternary 1 copy.

### 6. Writing move operations

```cpp
class Tensor {
  float* data_ = nullptr; size_t n_ = 0;
 public:
  Tensor(Tensor&& o) noexcept
      : data_(std::exchange(o.data_, nullptr)), n_(std::exchange(o.n_, 0)) {}
  Tensor& operator=(Tensor&& o) noexcept {
    if (this != &o) { delete[] data_; data_ = std::exchange(o.data_, nullptr); n_ = std::exchange(o.n_, 0); }
    return *this;
  }
};
```

- Mark them **`noexcept`**: `std::vector` reallocation uses `std::move_if_noexcept` to keep its strong guarantee and copies otherwise ([error handling](02-error-handling.md)).
- Leave the source destructible and assignable: null the pointer, zero the size.
- Prefer the rule of 0: a class whose members are `std::vector`, `std::string` and `std::unique_ptr` gets correct, `noexcept` moves generated for free.
- Moving a type that only holds scalars is a copy: moving doesn't help `std::array<float, 1024>`.

### 7. Ref-qualified member functions

A member function can be overloaded on whether `*this` is an lvalue or rvalue:

```cpp
struct Tile {
  std::vector<float> data;
  const std::vector<float>& get() const& { return data; }     // lvalue: return a view
  std::vector<float>        get() &&     { return std::move(data); }  // rvalue: steal
};
auto v = make_tile().get();   // moves the vector out of the temporary instead of copying
```

This avoids both the copy and the dangling reference you'd get from `const auto& v = make_tile().get();` with only the `const&` overload.

### Running example: a tile pipeline without hidden copies

```cpp
std::vector<std::vector<float>> tiles;
tiles.reserve(num_tiles);
for (int i = 0; i < num_tiles; ++i) {
  std::vector<float> t = pack_tile(A, i);   // guaranteed elision / NRVO: no copy
  tiles.push_back(std::move(t));            // move: 3 pointer copies, not 16 KB
}
tiles.emplace_back(64 * 64);                // constructed in place
```

Each `std::vector<float>` move copies three pointers (begin, end, capacity) regardless of size; a copy of a 64×64 FP32 tile is a 16 KB allocation plus memcpy.

### 🔬 P2: Edge cases

**C++20/23 implicit move widened.** C++20 (P1825) made `return x;` move when `x` is an rvalue-reference parameter or local, and when throwing a local. C++23 (P2266, "simpler implicit move") treats a returned id-expression as an xvalue directly, which also makes `T& f(T&& x) { return x; }` ill-formed (it used to return a dangling lvalue reference silently).

**`auto&&` in range-for.** `for (auto& b : vector<bool>)` fails to compile because `vector<bool>` yields proxy prvalues; `for (auto&& b : ...)` binds them. In generic code, `auto&&` is the safe default for "I might modify or might just read".

**Moving from members of rvalues.** `std::move(obj).member` is an xvalue: this moves only that member. `std::move(obj.member)` does the same but reads as "move the member even though obj stays alive", which is legitimate in a `&&`-qualified function.

**Perfect forwarding failure cases.** Braced initialisers (`f({1, 2})` can't deduce `T`), `0`/`NULL` as null pointers (deduced as `int`), overloaded function names, and bit-fields can't be forwarded. Fixes: pass a typed temporary (`std::vector<int>{1, 2}`), `nullptr`, a cast or lambda, a copy.

**`std::forward_like` (C++23).** Forwards a member with the value category of its owner: `std::forward_like<Self>(self.member)` in deducing-`this` code.

**Moved-from does not mean empty.** The standard says `std::unique_ptr` and `std::shared_ptr` are null after move, and containers in practice are empty, but `std::string` with SSO and user types may not be. Never read a moved-from object's value; assign or destroy it.

## In my work

Host-side accelerator code moves big things around: weight tensors, packed tile buffers, instruction streams for the NPU, compiled kernel binaries.
- **Move-only handles** (device buffers, run handles, kernel objects) make ownership explicit: the type system stops you from freeing a buffer twice or using one after handing it to a run.
- **Hidden copies** are the usual performance bug: `auto cfg = runtime.config();` copying a large struct each call; passing `std::vector<uint8_t>` instruction streams by value through three layers; `const` locals that are then `std::move`d (silently copied); range-for over a map with `auto` instead of `const auto&` copying every `std::pair<const std::string, Buffer>`.
- **MLIR** passes values like `SmallVector` and `DenseMap` around; returning them by value is cheap thanks to NRVO/moves, and `ArrayRef`/`StringRef` (non-owning views) are used for parameters so no copy or move happens at all.

Prompts:
- Where in a runtime API should a function take `T` by value and `std::move` it in (sink parameters), and where `const T&`?
- How would you find hidden copies of large buffers in a profile? (Hint: `perf` showing `memcpy` and `operator new` hot; clang-tidy's `performance-*` checks.)

## Across the industry

| | C++ | Rust | Swift |
|---|---|---|---|
| Default on assignment / passing | copy (unless the source is an rvalue) | move (copy only for `Copy` types) | copy of values (copy-on-write for collections) |
| Moved-from object | valid but unspecified, destructor still runs | statically unusable (compile error), no destructor | n/a (`consume` operator since 5.9) |
| Opt into moving | `std::move` | default | `consume` / `borrowing` parameters |
| Forwarding | `T&&` + `std::forward` | generics + ownership | generics |

## Gotchas

- **Using an object after moving from it** as if it kept its value.
- **`std::move` on a const object** silently copies.
- **`return std::move(local);`** blocks NRVO.
- **Forgetting `std::move` on a named `T&&` parameter**: you copy.
- **Forgetting `std::forward`** in a forwarding function: every argument is copied.
- **`std::move` twice from the same object** in one expression: `f(std::move(x), std::move(x))` — the second sees a moved-from value (argument order is unspecified, so either one might).
- **Non-noexcept move constructors** make `std::vector` copy.
- **`return cond ? a : b;`** copies; use two `return` statements.

## Lab

[`labs/cpp/04_value_categories_and_move.cpp`](../labs/cpp/04_value_categories_and_move.cpp) classifies ten expressions with `decltype((e))`, counts copies and moves for `std::move`, const objects, `push_back`/`emplace_back`, named rvalue references, forwarding and non-forwarding factories, every return form in the table above, and ref-qualified getters.

Predict before running:
1. Remove `noexcept` from `Counter(Counter&&)`. Which counts change? (None in this lab, because no vector grows. Add a loop of 17 `push_back`s without `reserve` and predict again.)
2. Make `nrvo()` return one of two locals depending on a parameter. Does NRVO still happen?
3. What prints if you call `make_forward(std::as_const(src))`?

## Recall
- Q:: What value category is a named variable of type `int&&`? ;; A:: lvalue: anything with a name is an lvalue, so you need std::move or std::forward to pass it on as an rvalue.
- Q:: Value category of `x++`, `++x` and `std::move(x)`? ;; A:: prvalue, lvalue, xvalue.
- Q:: How can you check an expression's value category in code? ;; A:: decltype((e)): T& → lvalue, T&& → xvalue, T → prvalue.
- Q:: What does std::move do at run time? ;; A:: Nothing: it's a static_cast to an rvalue reference; the move happens only if a move overload is then chosen.
- Q:: What happens if you std::move a const object into a new object? ;; A:: The copy constructor runs: const T&& can't bind to T&&, but it binds to const T&.
- Q:: Inside `void f(Widget&& w)`, does `store = w;` move? ;; A:: No, it copies: w is an lvalue. Write store = std::move(w);.
- Q:: State the reference-collapsing rule. ;; A:: Any & wins: & &, & && and && & collapse to &; only && && collapses to &&.
- Q:: When is `T&&` a forwarding reference? ;; A:: When T is deduced at that call (function template parameter, or auto&&); not for const T&& or when T is fixed by an enclosing class.
- Q:: What does std::forward<T>(x) do? ;; A:: Casts x to T&&: an lvalue reference if the original argument was an lvalue (T = U&), an rvalue reference otherwise.
- Q:: Why is `return std::move(local);` usually wrong? ;; A:: It disables NRVO (the operand isn't a plain name), giving one move instead of zero; plain return local already moves implicitly if not elided.
- Q:: Copies/moves for `return cond ? x : y;` with two locals? ;; A:: One copy: the conditional expression is an lvalue, so neither NRVO nor implicit move applies.
- Q:: What does C++17 guaranteed copy elision mean? ;; A:: A prvalue initialises the target object directly, so no copy or move constructor is called or even required to exist.
- Q:: What state is a moved-from std::vector in? ;; A:: Valid but unspecified (in practice empty); you may destroy it, assign to it or call functions without preconditions.
- Q:: What is a ref-qualified member function for? ;; A:: Overloading on whether *this is an lvalue or rvalue, e.g. a getter that returns a reference for lvalues and moves the member out of temporaries.

## You can now…
- [ ] Classify any expression as lvalue, xvalue or prvalue, and check it with decltype((e))
- [ ] Explain what std::move and std::forward do and implement both
- [ ] Explain forwarding references, reference collapsing and write a perfect-forwarding factory
- [ ] Predict the number of copies and moves for every return form
- [ ] Write correct noexcept move operations and explain the moved-from state
- [ ] Use ref-qualifiers to avoid copies from temporaries

## References
- S. Meyers, *Effective Modern C++*, chapter 5 (items 23–30)
- cppreference.com: Value categories, Copy elision, Reference declaration (collapsing)
- H. Hinnant, B. Stroustrup, B. Kozicki, "A Brief Introduction to Rvalue References" (N2027)
