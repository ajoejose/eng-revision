# C++

Part B — Programming · home of: C++ memory model, undefined behaviour

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Language core](01-language-core.md) | brief | 4w | declarations and const, references, initialisation, auto/decltype, conversions and promotions, the four casts, lifetime and lifetime extension, static init order, linkage and the ODR, ADL, overload resolution |
| 02 | [Error handling](02-error-handling.md) | brief | 4w | exceptions and unwinding, catching, basic/strong/nothrow guarantees, noexcept and vector, constructor failure, error codes, optional and expected, -fno-exceptions, contracts |
| 03 | [Classes and RAII](03-classes-and-raii.md) | core | 72h | invariants and init order, RAII wrappers, which special members are generated, rule of 0/3/5, copy-and-swap, operators and <=>, virtual dispatch traps, multiple and virtual inheritance, dynamic_cast |
| 04 | [Value categories and move semantics](04-value-categories-and-move.md) | core | 72h | lvalue/xvalue/prvalue, rvalue refs, std::move/forward, forwarding refs and collapsing, copy elision and return rules, writing moves, ref-qualifiers |
| 05 | [Smart pointers and ownership](05-smart-pointers-and-ownership.md) | core | 72h | unique_ptr, shared_ptr control block, make_shared, weak_ptr, custom deleters, ownership in APIs, enable_shared_from_this |
| 06 | [Object model and ABI](06-object-model-and-abi.md) | core | 1w | layout, alignment and padding, EBO, trivial/standard-layout types, vtables and devirtualisation, MI thunks, RTTI, mangling, Itanium ABI and calling conventions, ABI breaks |
| 07 | [Lambdas and functional style](07-lambdas.md) | brief | 1w | closures and captures, mutable, init-capture, generic/template lambdas, recursion, std::function vs function_ref vs templates, C callbacks |
| 08 | [Templates and generic code](08-templates-and-generic-code.md) | core | 1w | deduction, instantiation, specialisation vs overloading, NTTPs, two-phase lookup, SFINAE → if constexpr → concepts → reflection, variadics, traits, CRTP, compile-time cost |
| 09 | [Compile-time programming](09-compile-time-programming.md) | brief | 4w | constexpr by standard, consteval, constinit, if consteval, static_assert, compile-time tables, templates vs constexpr |
| 10 | [Memory model and atomics](10-memory-model-and-atomics.md) | core | 72h | data races, happens-before, memory orders and litmus tests, fences, CAS and ABA, hardware mappings, false sharing, SPSC ring buffer (links 02/07) |
| 11 | [Concurrency library](11-concurrency-library.md) | brief | 1w | thread/jthread and stop tokens, mutexes and locks, condition variables, blocking queue, thread pool, futures, latch/barrier/semaphore, std::execution |
| 12 | [STL internals](12-stl-internals.md) | core | 1w | vector implementation and growth, iterator invalidation, deque/list, unordered_map buckets and Swiss tables, red-black trees, SSO, allocators and PMR, algorithm guarantees, choosing containers |
| 13 | [Modern library types](13-modern-library.md) | brief | 4w | optional, variant/visit, any, string_view, span, mdspan layouts, format/print, ranges and views, <bit>, <stdfloat>, simd and linalg |
| 14 | [Undefined behaviour and performance](14-undefined-behaviour-and-performance.md) | core | 72h | UB vs unspecified vs erroneous, UB catalogue, measured optimiser exploits, strict aliasing and legal punning, restrict, lifetime and launder, assumptions, finding UB |
| 15 | [Idioms](15-idioms.md) | brief | 4w | pimpl, type erasure, small-buffer optimisation, policy-based design, strong types, scope guards, passkey, NVI, copy-on-write |
| 16 | [Coroutines and modules](16-coroutines-and-modules.md) | brief | none | coroutine frames, promise types, awaiters, symmetric transfer, generators and tasks, lifetime pitfalls, modules vs headers, import std |
| 17 | [What each standard added (C++11 → C++26)](17-standards-cpp11-to-cpp26.md) | brief | 4w | one table per standard linked to topic pages, evolution timelines, feature-test macros, toolchain support |
