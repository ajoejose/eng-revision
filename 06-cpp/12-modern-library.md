---
title: "Modern library types"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Modern library types

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** optional, variant, string_view, span, mdspan, format/print, ranges, `<bit>`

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
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: How do you act on a variant's current type? ;; A:: std::visit with a visitor.
- Q:: Which standard added span and mdspan? ;; A:: span in C++20, mdspan in C++23.
- Q:: How do you print with C++23? ;; A:: std::print("{}\n", x);
- Q:: Are range views eager or lazy? ;; A:: Lazy.
- Q:: Function to reinterpret bits of a float safely? ;; A:: std::bit_cast.

## You can now…
- [ ] TODO

## References
TODO
