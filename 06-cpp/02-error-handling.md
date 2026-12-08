---
title: "Error handling"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Error handling

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** exceptions and their cost, noexcept, error codes, optional → expected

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
- Q:: Three exception-safety guarantees? ;; A:: Basic, strong, nothrow.
- Q:: What happens if an exception escapes a destructor during unwinding? ;; A:: std::terminate is called.
- Q:: What is 'zero-cost' exception handling? ;; A:: No runtime cost when nothing throws; the cost is paid via tables and unwinding when an exception happens.
- Q:: C++ version of std::expected? ;; A:: C++23.
- Q:: How do you build without exceptions in GCC/Clang? ;; A:: -fno-exceptions.

## You can now…
- [ ] TODO

## References
TODO
