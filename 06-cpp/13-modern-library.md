---
title: "Modern library types"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Modern library types

> **Prereqs:** [templates and generic code](08-templates-and-generic-code.md), [STL internals](12-stl-internals.md) · **Home of:** `optional`, `variant`/`visit`, `any`, `string_view`, `span`, `mdspan`, `format`/`print`, ranges and views, `<bit>`, `<stdfloat>`, C++26 `std::simd` and `std::linalg` · **Used by:** [tensors and layouts](../01-foundations/07-tensors-and-layouts.md), [number formats](../10-dl-fundamentals/06-number-formats.md), [idioms](15-idioms.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Vocabulary types** say what a value means: `optional<T>` (maybe a T), `expected<T, E>` (a T or an error, [error handling](02-error-handling.md)), `variant<Ts...>` (exactly one of several types, a type-safe union), `any` (anything, type-erased).
- **Views** don't own: `string_view` (chars), `span<T>` (contiguous elements; static or dynamic extent), `mdspan` (C++23, a multidimensional view with extents and a **layout policy**: row-major, column-major or strided). They're cheap to pass by value and dangle if the owner dies.
- **Ranges** (C++20): algorithms take whole ranges and **projections** (`ranges::sort(v, {}, &K::ms)`); **views** compose lazily: `iota(1, 100) | filter(even) | transform(square) | take(4)` computes only 4 results. C++23 adds `zip`, `enumerate`, `chunk`, `slide`, `stride`, `ranges::to`.
- **`std::format`** (C++20) / **`std::print`** (C++23): type-safe, compile-time-checked Python-style formatting, faster than iostreams.
- **`<bit>`**: `bit_cast` (the legal way to reinterpret bits), `popcount`, `countl_zero`, `bit_width`, `has_single_bit`, `rotl`, `byteswap`. **`<stdfloat>`** (C++23) adds `std::float16_t` and `std::bfloat16_t`. C++26 adds **`std::simd`** (portable vectors) and **`std::linalg`** (BLAS-style algorithms on `mdspan`).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *variant vs inheritance with virtual functions?* — `variant` is a closed set of types known at compile time, stored inline (no heap), dispatched with `std::visit` (a jump table, inlinable); adding an *operation* is easy, adding a *type* means touching every visitor. Virtual functions are an open set (new derived types without recompiling users), need heap allocation for polymorphic storage and dispatch through vtables; adding a type is easy, adding an operation touches every class.
2. *What's mdspan for?* — Passing a multidimensional array (a tensor tile) as a non-owning view with shape and layout, `A[i, j]` indexing, compile-time or run-time extents, and pluggable layouts (`layout_right` row-major, `layout_left` column-major, `layout_stride`) and accessors, without copying or committing to one storage type.
3. *Why use bit_cast instead of reinterpret_cast or a union?* — Reading a float's bits through an `int*` breaks strict aliasing (UB), and union punning is UB in C++. `std::bit_cast<uint32_t>(f)` is defined, `constexpr`, and compiles to a register move.

</details>
<!-- p0:end -->

---

## Why it exists

Before C++17, "maybe a value" was a sentinel (`-1`, `nullptr`), "one of several types" was a hand-rolled tagged union, "a view of an array" was a pointer and a length passed separately, and formatting was `printf` (unsafe) or iostreams (slow, verbose). Each library-level vocabulary type makes intent visible in the signature, removes a class of bugs and usually costs nothing at run time. For kernel and tensor code, `span`, `mdspan`, `bit_cast`, `<stdfloat>`, and C++26's `simd` and `linalg` bring tensors, reduced-precision types and SIMD into standard C++.

## Mental model

```
 owning:         T   optional<T>   expected<T,E>   variant<A,B,C>   any   vector<T>   string
                 └── inline storage (no heap) ──────────────────┘    heap for big types
 non-owning:     string_view = {ptr, len}     span<T> = {ptr, len}     span<T, 4> = {ptr}
                 mdspan<T, extents<..>, layout> = {ptr, extents (+strides)}   ← "how to index ptr"
 lazy pipeline:  source | view | view | view   → nothing runs until you iterate
```

## Core concepts

### 1. `std::optional<T>` (C++17)

Holds a `T` or nothing, inline (size ≈ `sizeof(T)` + a flag, padded).

```cpp
std::optional<int> find_tile(const std::vector<int>& ids, int want);
if (auto idx = find_tile(ids, 9)) use(*idx);          // contextual bool
int i = find_tile(ids, 4).value_or(-1);
auto scaled = find_tile(ids, 3).transform([](int i) { return i * 10; });   // C++23 monadic ops:
auto fallback = find_tile(ids, 4).or_else([] { return std::optional<int>(0); });  // and_then too
```

`*opt` on an empty optional is UB; `.value()` throws `bad_optional_access`. `optional<T&>` arrived in C++26; before that use `T*`. Don't use `optional<bool>` or `optional<T*>` where the extra state is confusing.

### 2. `std::variant<Ts...>` (C++17)

A type-safe union: holds exactly one of `Ts...`, stores it inline (size = largest alternative + an index), and knows which one it holds.

```cpp
template <class... Fs> struct overloaded : Fs... { using Fs::operator()...; };   // the visitor helper
using Op = std::variant<Conv, MatMul, Relu>;
long flops(const Op& op) {
  return std::visit(overloaded{
      [](const Conv& c)    { return 2L * c.k * c.k; },
      [](const MatMul& mm) { return 2L * mm.m * mm.n * mm.k; },
      [](const Relu&)      { return 0L; }}, op);
}
```

- `std::visit` dispatches through a compile-time table (or a switch); a visitor that doesn't handle every alternative fails to compile, which makes variants good for closed sets like IR node kinds, tokens and events.
- Access: `std::get<T>(v)` (throws `bad_variant_access`), `std::get_if<T>(&v)` (pointer or null), `std::holds_alternative<T>(v)`, `v.index()`.
- `valueless_by_exception()`: if an assignment's constructor throws after the old value was destroyed, the variant holds nothing. Rare, but possible.
- `std::monostate` as the first alternative gives a default-constructible "empty" state.

### 3. `std::any`

Holds any copyable type, type-erased, with a small buffer (8 bytes in libstdc++) and a heap allocation otherwise. `std::any_cast<T>(a)` throws on a type mismatch. Useful for plugin attributes and heterogeneous property bags; usually `variant` or a proper interface is better.

### 4. `std::string_view` and `std::span`

Both are `{pointer, length}` (a `span<T, N>` with a static extent is just a pointer). Pass them by value.

```cpp
float sum(std::span<const float> xs);                 // accepts vector, array, C array, sub-range
sum(v);  sum(arr);  sum(std::span(v).subspan(4));
void scale4(std::span<float, 4> v, float a);          // static extent: size checked at compile time
std::string_view line = "matmul:64x64x64";
auto op = line.substr(0, line.find(':'));             // no allocation
```

- `string_view` isn't null-terminated: don't pass `sv.data()` to C functions expecting a C string.
- **Dangling:** `std::string_view sv = make_string();` and `std::span<int> s = make_vector();` point into temporaries that die at the semicolon. Views must not outlive their owner; they're for parameters and local use, rarely for members.
- `span` replaces `(T* ptr, size_t n)` pairs in buffer APIs and enables bounds-checked access in hardened library builds.

### 5. `std::mdspan` (C++23)

A non-owning multidimensional view: a pointer plus **extents** (each static or dynamic), a **layout mapping** (index → offset) and an **accessor** (offset → reference).

```cpp
std::mdspan A(ptr, M, K);                                     // dynamic extents, row-major
float x = A[i, k];                                            // C++23 multidimensional operator[]
std::mdspan<float, std::extents<int, 16, 16>> tile(p);        // static 16×16: extents cost nothing
std::mdspan<float, std::dextents<int, 2>, std::layout_left> colmajor(p, M, N);   // column-major
// layout_stride: arbitrary strides, e.g. a transposed or sub-sampled view
auto sub = std::submdspan(A, std::tuple{0, 8}, std::full_extent);   // C++26: rows 0..7, all columns
```

| Layout | Offset of `[i, j]` | Same as |
|---|---|---|
| `layout_right` | `i * N + j` | C / NumPy default (row-major) |
| `layout_left` | `i + j * M` | Fortran / BLAS / Eigen default (column-major) |
| `layout_stride` | `i * s0 + j * s1` | NumPy strides, PyTorch `as_strided`, MLIR `strided<>` |

Custom layouts express tiled and blocked formats (the "tiled layouts" NPUs and GPUs use, [tensors and layouts](../01-foundations/07-tensors-and-layouts.md)) without changing the code that indexes them; custom accessors can add `restrict`-like aliasing hints, atomic access or on-the-fly dequantisation. Library support: libc++ and recent libstdc++; the reference implementation (Kokkos `mdspan`) works with C++17 compilers. The lab uses `std::mdspan` when the library has it, and an equivalent 6-line `View2D` otherwise.

### 6. `std::format` and `std::print`

```cpp
std::format("{:>8.3f}|", 3.14159);        // "   3.142|"
std::format("{:#06x} {:b}", 255, 5);      // "0x00ff 101"
std::format("{1}-{0}", "a", "b");         // "b-a"
std::print("{} ran in {:.2f} ms\n", name, ms);   // C++23, writes to stdout
```

Format strings are checked at compile time (a wrong type or count is a compile error), arguments are type-safe, and output is much faster than iostreams. User types become formattable by specialising `std::formatter<T>`. C++23 can format ranges (`std::format("{}", v)` → `[1, 2, 3]`). `std::format_to(std::back_inserter(buf), ...)` avoids temporaries.

### 7. Ranges and views (C++20)

Two parts: **range algorithms** and **views**.

```cpp
std::ranges::sort(v);                                         // whole container, no begin/end
std::ranges::sort(kernels, {}, &Kernel::ms);                  // projection: sort by a member
auto it = std::ranges::find(ids, 9);

auto pipeline = std::views::iota(1, 100)                     // 1, 2, 3, ...
              | std::views::filter([](int x) { return x % 2 == 0; })
              | std::views::transform([](int x) { return x * x; })
              | std::views::take(4);                          // nothing has run yet
for (int x : pipeline) ...                                    // 4, 16, 36, 64: computed on demand
for (auto [name, size] : std::views::zip(names, sizes)) ...   // C++23
for (auto [i, x] : std::views::enumerate(v)) ...              // C++23
auto vec = pipeline | std::ranges::to<std::vector>();         // C++23
```

Views are **lazy** (computed as you iterate) and **cheap to copy**. Useful adaptors: `filter`, `transform`, `take`/`drop`, `reverse`, `keys`/`values`, `split`, `join`, `zip`, `enumerate`, `chunk(n)`, `slide(n)`, `stride(n)`, `cartesian_product` (loop nests over tile indices).

Gotchas: `filter_view` caches its first element, so iterating it as `const` doesn't compile and modifying elements so they no longer match the predicate is UB; a view returned from a function that refers to a local container dangles; long pipelines can compile slowly and are harder to debug; performance is usually equal to hand-written loops, but check hot loops (some adaptors block vectorisation).

### 8. `<bit>` and `<stdfloat>`

| Function | Does |
|---|---|
| `std::bit_cast<To>(from)` | reinterpret bits between same-size trivially copyable types (defined, constexpr) |
| `popcount`, `countl_zero`, `countr_zero`, `countl_one` | bit counting (one instruction: `popcnt`, `lzcnt`, `tzcnt`) |
| `bit_width(x)` | number of bits needed (`floor(log2(x)) + 1`) |
| `has_single_bit`, `bit_ceil`, `bit_floor` | power-of-two tests and rounding |
| `rotl`, `rotr` | rotations |
| `byteswap` (C++23) | reverse bytes (endianness conversion) |
| `std::endian::native` | the platform's byte order |

**bf16 by hand** (truncate FP32 to its top 16 bits with round-to-nearest-even):

```cpp
std::uint16_t to_bf16(float f) {
  std::uint32_t u = std::bit_cast<std::uint32_t>(f);
  u += 0x7FFF + ((u >> 16) & 1);         // round to nearest, ties to even (NaN handling omitted)
  return static_cast<std::uint16_t>(u >> 16);
}
```

C++23's **`<stdfloat>`** provides `std::float16_t`, `std::bfloat16_t`, `std::float32_t`, `std::float64_t` and `std::float128_t` as real arithmetic types with literal suffixes (`1.0bf16`), when the compiler supports them (GCC 13+ on x86 and AArch64; Clang support is still in progress). The lab checks that `std::bfloat16_t` rounds the same way as `to_bf16` ([number formats](../10-dl-fundamentals/06-number-formats.md)).

### 9. Coming in C++26: `std::simd` and `std::linalg`

- **`std::simd<T, Abi>`** (P1928): portable data-parallel types. `std::simd<float> a(ptr, std::simd_flags::aligned)`, element-wise arithmetic, masks with `where`, reductions. It's a standard version of `std::experimental::simd`, for writing vector code once for AVX-512, NEON and SVE.
- **`std::linalg`** (P1673): BLAS-like algorithms (`matrix_product`, `matrix_vector_product`, `triangular_matrix_solve`, `dot`, `scaled`, `transposed`) over `mdspan`, with execution policies. Implementations can call a tuned BLAS underneath.

Both are in the C++26 working draft; library support is starting to appear *(verify per toolchain)*.

### 🔬 P2: Details for deep rounds

**How `std::visit` dispatches.** Implementations generate a table of function pointers indexed by `v.index()` (multi-dimensional for several variants), or a `switch` for variants with few alternatives (recent libstdc++), which compilers can inline. It's usually as fast as a hand-written `switch` on an enum, and faster than a virtual call when the visitor inlines.

**Expression problem.** Variants make adding operations easy and adding types hard; class hierarchies the reverse. Compilers use both: MLIR ops are an open set (dialects add types), so they use interfaces; a tokenizer's token kinds are closed, so a variant or enum fits.

**Views and `const`.** Some views (`filter`, `drop_while`, `reverse` on non-common ranges) cache `begin()` on first call to guarantee amortised O(1) `begin()`, so they're not const-iterable and are not safe to iterate from two threads at once. Take views by value or forwarding reference (`auto&&`), not `const&`.

**`std::format` internals.** The format string is parsed at compile time through a `consteval` constructor of `std::format_string<Args...>`; run-time strings need `std::vformat`. Floating-point output uses shortest round-trip (Ryū-style) algorithms via `std::to_chars`, which is also the fastest standard way to convert numbers to text.

## In my work

`mdspan` is the standard way to pass a tensor tile with shape and layout to a host-side reference implementation or a kernel wrapper without copying; its layout policies map directly to row-major, column-major and the blocked/tiled layouts accelerators use, and `std::linalg` over `mdspan` is a reasonable reference GEMM for validation. `span` replaces pointer + size in DMA buffer APIs. `bit_cast` (and now `std::bfloat16_t`) is how reference code builds and checks bf16/fp16/fp8 values bit-exactly against hardware results. `variant` models closed sets in tools (instruction kinds in a small assembler, command-packet types), and `std::format` is the logging workhorse.

Prompt: how would you express an NPU's tiled layout (say, 4×8 blocks stored contiguously) as a custom `mdspan` layout mapping, so a reference implementation can index it as `A[i, j]`?

## Across the industry

| Concept | C++ | Elsewhere |
|---|---|---|
| maybe a value | `optional` | Rust `Option`, Python `None`, Haskell `Maybe` |
| value or error | `expected` | Rust `Result`, absl `StatusOr`, `llvm::Expected` |
| tagged union | `variant` | Rust `enum`, Swift `enum` with payloads, TypeScript unions |
| tensor view | `mdspan` | Kokkos `View`, NumPy strides, PyTorch `Tensor` strides, MLIR `MemRefType` |
| lazy pipelines | ranges | Rust iterators, Python generators, C# LINQ |
| portable SIMD | `std::simd` (C++26) | Rust `std::simd`, Highway, xsimd |
| formatting | `std::format` | Python f-strings, Rust `format!`, `{fmt}` (the library `std::format` came from) |

## Gotchas

- A `string_view`/`span` of a temporary dangles immediately.
- `string_view::data()` isn't null-terminated.
- `*opt` / `*expected` without checking is UB.
- `std::get<T>` on the wrong alternative throws; `get_if` returns null.
- A `variant` whose first alternative isn't default-constructible isn't default-constructible (add `std::monostate`).
- Iterating a `filter` view as `const` doesn't compile; modifying elements so they fail the predicate is UB.
- `std::views::iota(0, v.size())` mixes `int` and `size_t`: use `iota(0uz, v.size())` (C++23 `uz` suffix).
- `bit_cast` requires equal sizes and trivially copyable types.

## Lab

[`labs/cpp/13_modern_library.cpp`](../labs/cpp/13_modern_library.cpp) uses `optional` monadic operations, a `variant` op graph with `visit`, `string_view` parsing, `span` with static and dynamic extents, a 2-D view (or `std::mdspan` when available), a ranges pipeline with `zip`, projections and `chunk`, `std::format`, every `<bit>` function above, a hand-written bf16 conversion, and `std::bfloat16_t` where the compiler has it.

Try:
1. Add `Softmax{}` to `Op` without updating `flops`. What error do you get?
2. Print `sizeof(std::optional<double>)`, `sizeof(std::variant<char, double>)` and `sizeof(std::any)`. Explain each.
3. Convert `0x7FC00000` (a NaN) with `to_bf16`. Is the result still a NaN? Fix the function.

## Recall
- Q:: What does std::optional<T> cost in memory? ;; A:: About sizeof(T) plus a bool flag (padded); no heap.
- Q:: How is std::variant stored? ;; A:: Inline: space for the largest alternative plus an index; no heap allocation.
- Q:: What does the `overloaded` helper do? ;; A:: Inherits from several lambdas and brings all their operator()s into one overload set, so one visitor handles every variant alternative.
- Q:: When can a variant be valueless? ;; A:: When an exception is thrown during assignment/emplace after the old value was destroyed (valueless_by_exception()).
- Q:: variant vs virtual functions, in one line each? ;; A:: variant: closed set of types, inline storage, easy to add operations. Virtual: open set of types, heap and vtables, easy to add types.
- Q:: What are mdspan's three customisation points? ;; A:: Extents (static/dynamic sizes), layout mapping (index → offset: layout_right, layout_left, layout_stride, custom), accessor (offset → element access).
- Q:: Offset of A[i, j] for layout_right and layout_left? ;; A:: layout_right: i*N + j (row-major). layout_left: i + j*M (column-major).
- Q:: What does a ranges pipeline like `iota | filter | transform | take(4)` compute before iteration? ;; A:: Nothing: views are lazy and produce elements on demand.
- Q:: What is a projection in range algorithms? ;; A:: A callable applied to each element before comparison, e.g. ranges::sort(v, {}, &K::ms) sorts by a member.
- Q:: Why is std::bit_cast preferred over reinterpret_cast for float bits? ;; A:: It's defined behaviour (no strict-aliasing violation), constexpr and compiles to a move.
- Q:: What does `u += 0x7FFF + ((u >> 16) & 1); u >>= 16;` do to a float's bits? ;; A:: Converts FP32 to bf16 with round-to-nearest-even.
- Q:: What do std::simd and std::linalg (C++26) provide? ;; A:: Portable SIMD vector types with masks and reductions; BLAS-style linear algebra over mdspan.

## You can now…
- [ ] Choose between optional, expected, variant and any
- [ ] Use variant with visit and the overloaded pattern, and compare it with virtual dispatch
- [ ] Pass contiguous and multidimensional data with span and mdspan, and avoid dangling views
- [ ] Explain mdspan layouts and how custom layouts express tiled formats
- [ ] Write lazy range pipelines and range algorithms with projections
- [ ] Use std::format and the <bit> functions, and convert FP32 to bf16 bit-exactly

## References
- cppreference: std::optional, std::variant, std::span, std::mdspan, Ranges library, std::format, <bit>, <stdfloat>
- P0009 (mdspan), P1673 (linalg), P1928 (simd)
- B. Filipek, *C++17 in Detail*; T. Winters et al., Abseil Tips (string_view, variant)
