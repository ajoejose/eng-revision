# C++

Part B — Programming · home of: C++ memory model, undefined behaviour

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Language core](01-language-core.md) | brief | 4w | types, references, const, scopes, lifetime, ODR, linkage, namespaces |
| 02 | [Error handling](02-error-handling.md) | brief | 4w | exceptions and their cost, noexcept, error codes, optional → expected |
| 03 | [Classes and RAII](03-classes-and-raii.md) | core | 72h | special member functions, RAII, rule of 0/3/5, inheritance, virtual dispatch |
| 04 | [Value categories and move semantics](04-value-categories-and-move.md) | core | 72h | lvalue/prvalue/xvalue, rvalue references, std::move, std::forward, copy elision |
| 05 | [Object model and ABI](05-object-model-and-abi.md) | core | 1w | object layout, vtables, alignment and padding, EBO, name mangling, Itanium ABI |
| 06 | [Lambdas and functional style](06-lambdas.md) | brief | 1w | captures, generic lambdas, init-capture, std::function cost |
| 07 | [Templates and generic code](07-templates-and-generic-code.md) | core | 1w | SFINAE → if constexpr → concepts → reflection, CRTP, type traits, variadics |
| 08 | [Compile-time programming](08-compile-time-programming.md) | brief | 4w | constexpr evolution, consteval, constinit, static_assert |
| 09 | [Memory model and atomics](09-memory-model-and-atomics.md) | core | 72h | happens-before, memory orderings, fences, false sharing, mapping to hardware (links 02/07) |
| 10 | [Concurrency library](10-concurrency-library.md) | brief | 1w | thread/jthread, mutex, condition_variable, latch/barrier/semaphore, future, std::execution |
| 11 | [STL internals](11-stl-internals.md) | core | 1w | vector growth, unordered_map buckets, iterator invalidation, SSO, allocators, PMR |
| 12 | [Modern library types](12-modern-library.md) | brief | 4w | optional, variant, string_view, span, mdspan, format/print, ranges, `<bit>` |
| 13 | [Undefined behaviour and performance](13-undefined-behaviour-and-performance.md) | core | 72h | UB catalogue, strict aliasing, signed overflow, lifetime, what optimisers assume |
| 14 | [Idioms](14-idioms.md) | brief | 4w | pimpl, type erasure, policy-based design, small-buffer optimisation |
| 15 | [Coroutines and modules](15-coroutines-and-modules.md) | brief | none | coroutine mechanics and promise types, modules vs headers |
| 16 | [What each standard added (C++11 → C++26)](16-standards-cpp11-to-cpp26.md) | brief | 4w | one table per standard: every feature, a one-line summary and a link to its topic page; feature-evolution timelines |
