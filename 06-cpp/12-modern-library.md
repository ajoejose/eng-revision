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

> **Prereqs:** [language core](01-language-core.md), [templates and generic code](07-templates-and-generic-code.md) · **Home of:** vocabulary types and views · **Used by:** [idioms](14-idioms.md), [standards C++11 to C++26](16-standards-cpp11-to-cpp26.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `optional<T>` (maybe a value), `variant<Ts…>` (type-safe union, visit with `std::visit`), `any` (any type, type-erased).
- `string_view` and `span<T>` are non-owning views: cheap to pass, but must not outlive the data.
- `mdspan` (C++23) is a multidimensional view with layouts: a natural tensor view in C++.
- `std::format` / `std::print` give type-safe formatting; **ranges** compose algorithms lazily with views (`| filter | transform`).
- `<bit>`: `bit_cast`, `popcount`, `countl_zero`, `has_single_bit`, `byteswap` (C++23).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why can string_view dangle?* — It doesn't own the characters; if the underlying string is destroyed or reallocated, the view points to freed memory.
2. *What is mdspan useful for?* — Viewing a flat buffer as a multidimensional array with chosen layout (row-major, column-major, strided) without copying, like a tensor view.
3. *variant vs inheritance?* — variant is a closed set of types with value semantics and no heap allocation; inheritance is open-ended with dynamic dispatch.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Old C++ expressed "maybe a value", "one of several types", "a slice of an array" with raw pointers, sentinel values, unions and size parameters. The modern library gives each a named, checked type, which makes interfaces clearer and bugs rarer.

## Mental model
Two families: **owning vocabulary types** (hold a value) and **non-owning views** (point at someone else's data).
```
owning:     optional<T>   variant<A,B,C>   any   expected<T,E>
views:      string_view   span<T>   mdspan<T, extents, layout>   ranges views
```
Views are cheap to copy and pass by value, but must never outlive what they view.

## Core concepts
- **optional<T>** (C++17): `if (auto v = find(x)) use(*v);`, `value_or(d)`; C++23 adds `and_then`, `transform`, `or_else`.
- **variant<Ts…>** (C++17): tagged union; `std::visit(overloaded{[](int i){…}, [](float f){…}}, v)`; `holds_alternative`, `get_if`.
- **expected<T, E>** (C++23): value or error, with monadic chaining; see [error handling](02-error-handling.md).
- **string_view** (C++17), **span<T>** (C++20): pointer + length; `span<float, 16>` has static extent.
- **mdspan** (C++23): multidimensional view with extents and a **layout policy** (`layout_right` = row-major, `layout_left` = column-major, `layout_stride`); `submdspan` in C++26.
```cpp
std::mdspan A(ptr, M, K);          // 2-D row-major view
float x = A[i, k];                 // C++23 multidimensional subscript
```
- **format / print** (C++20 / C++23): `std::format("{:>8.3f}", x)`, `std::print("{} {}\n", a, b)`; compile-time checked format strings.
- **Ranges** (C++20): algorithms take ranges (`std::ranges::sort(v)`); lazy views compose: `v | views::filter(pred) | views::transform(f) | views::take(10)`. C++23 adds `zip`, `enumerate`, `chunk`, `ranges::to`.
- **`<bit>`** (C++20): `bit_cast<uint32_t>(f)` (safe type punning), `popcount`, `countl_zero`, `bit_width`, `has_single_bit`, `rotl`; `byteswap` in C++23.

## In my work
`mdspan` is the standard way to pass a tensor tile with shape and layout to a host-side reference or a kernel wrapper without copying, and `span` replaces pointer + size in DMA buffer APIs. `bit_cast` is the correct way to reinterpret float bits (e.g. building bf16 by truncating FP32), replacing UB-prone `reinterpret_cast`.

## Across the industry
| Concept | C++ | Elsewhere |
|---|---|---|
| maybe value | `optional` | Rust `Option`, Python `None` |
| value or error | `expected` | Rust `Result`, absl `StatusOr` |
| tensor view | `mdspan` | Kokkos View, NumPy strides, LLVM/MLIR `MemRefType` |
| lazy pipelines | ranges | Rust iterators, Python generators |

## Gotchas
- `string_view` of a temporary `std::string` dangles immediately.
- `optional<T&>` isn't allowed until C++26.
- Range views that capture by reference can dangle when returned from functions.
- `variant` can become valueless if an exception is thrown during assignment.

## Recall
- Q:: How do you act on a variant's current type? ;; A:: std::visit with a visitor.
- Q:: Which standard added span and mdspan? ;; A:: span in C++20, mdspan in C++23.
- Q:: How do you print with C++23? ;; A:: std::print("{}\n", x);
- Q:: Are range views eager or lazy? ;; A:: Lazy.
- Q:: Function to reinterpret bits of a float safely? ;; A:: std::bit_cast.

## You can now…
- [ ] Choose between optional, variant, expected and any
- [ ] Pass tensors as mdspan with explicit layouts
- [ ] Write a lazy ranges pipeline and std::format output

## References
- cppreference: Utilities library, Ranges library, std::mdspan, <bit>
- P0009 (mdspan) and P2300-era library papers
