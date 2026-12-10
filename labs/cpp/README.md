# C++ labs

One self-checking program per page of [06-cpp](../../06-cpp/README.md). Each prints what it demonstrates, checks every claim with `CHECK(...)`, and exits non-zero if any check fails, so `ctest` doubles as a regression test for the notes.

```bash
cd labs
cmake -B build && cmake --build build -j && ctest --test-dir build -R cpp_ --output-on-failure
./build/cpp/cpp_10_memory_model_and_atomics          # run one lab and read its output

# with sanitizers (do this regularly)
cmake -B build-asan -DLAB_SANITIZE=address,undefined && cmake --build build-asan -j && ctest --test-dir build-asan -R cpp_
cmake -B build-tsan -DLAB_SANITIZE=thread && cmake --build build-tsan -j && ctest --test-dir build-tsan -R "cpp_(05|10|11)"

# deliberately broken programs (not in ctest): how optimisers exploit UB
./cpp/ub/run.sh                                      # CXX=clang++ ./cpp/ub/run.sh to compare
```

Requirements: GCC 13+ (reference compiler) or Clang 17+, C++23 mode, CMake 3.20+. A few features are guarded with feature-test macros and skipped where the standard library lacks them (`std::expected` with Clang + libstdc++ 13, `std::mdspan`, `std::bfloat16_t`); [`17_feature_report`](17_feature_report.cpp) shows what your toolchain has.

| Lab | Page | What it proves |
|---|---|---|
| [01_language_core](01_language_core.cpp) | [01](../../06-cpp/01-language-core.md) | `auto`/`decltype` deduction, braces vs parens, lifetime extension, promotions and signed/unsigned traps, casts, ADL, overload ranking |
| [02_error_handling](02_error_handling.cpp) | [02](../../06-cpp/02-error-handling.md) | unwinding order, slicing in `catch`, strong vs basic guarantee, `noexcept` and vector (31 moves vs 31 copies), `expected` chains, `exception_ptr` |
| [03-classes-and-raii.cpp](../../06-cpp/03-classes-and-raii.cpp) (literate) | [03](../../06-cpp/03-classes-and-raii.md) | leak-free RAII under exceptions, init order, a destructor silently disabling moves, copy-and-swap, five inheritance traps, the diamond, `<=>` |
| [04_value_categories_and_move](04_value_categories_and_move.cpp) | [04](../../06-cpp/04-value-categories-and-move.md) | value categories via `decltype((e))`, copy/move counts for every return form, forwarding, ref-qualifiers |
| [05-smart-pointers-and-ownership.cpp](../../06-cpp/05-smart-pointers-and-ownership.cpp) (literate) | [05](../../06-cpp/05-smart-pointers-and-ownership.md) | `unique_ptr` sizes, `make_shared` 1 vs 2 allocations, weak_ptr memory retention, cycles, `shared_from_this`, aliasing, `MiniUnique`/`MiniShared` |
| [06_object_model_and_abi](06_object_model_and_abi.cpp) | [06](../../06-cpp/06-object-model-and-abi.md) | padding, EBO, vptr sizes, +16 pointer adjustment, trivially-copyable descriptors, demangling |
| [07_lambdas](07_lambdas.cpp) | [07](../../06-cpp/07-lambdas.md) | closures as classes, captures, `mutable`, init-capture, `[this]` vs `[*this]`, `std::function` allocations |
| [08_templates](08_templates.cpp) | [08](../../06-cpp/08-templates-and-generic-code.md) | overloading vs specialisation, SFINAE/`if constexpr`/concepts, subsumption, folds, CRTP, two-phase lookup, a templated micro-kernel |
| [09_compile_time](09_compile_time.cpp) | [09](../../06-cpp/09-compile-time-programming.md) | constexpr by standard, constexpr `vector`/`string`, `consteval` hashes, `if consteval`, LUTs, tile budgets |
| [10-memory-model-and-atomics.cpp](../../06-cpp/10-memory-model-and-atomics.cpp) (literate) | [10](../../06-cpp/10-memory-model-and-atomics.md) | message passing, SPSC ring (2 M items), CAS loop, TTAS spinlock, store-buffering litmus test, false sharing (≈9×) |
| [11-concurrency-library.cpp](../../06-cpp/11-concurrency-library.cpp) (literate) | [11](../../06-cpp/11-concurrency-library.md) | `jthread` + stop tokens, `scoped_lock`, blocking queue, thread pool with futures, latch/barrier/semaphore |
| [12-stl-internals.cpp](../../06-cpp/12-stl-internals.cpp) (literate) | [12](../../06-cpp/12-stl-internals.md) | `MiniVec`, growth and invalidation, rehash with stable references, `map` traps, SSO, PMR with zero heap allocations |
| [13_modern_library](13_modern_library.cpp) | [13](../../06-cpp/13-modern-library.md) | `optional`, `variant`/`visit`, `span`, 2-D views, ranges, `format`, `<bit>`, bf16 rounding |
| [14_ub_and_performance](14_ub_and_performance.cpp) + [ub/](ub/run.sh) | [14](../../06-cpp/14-undefined-behaviour-and-performance.md) | defined alternatives to UB; the `ub/` demos show `-O0` vs `-O2` vs sanitizer behaviour |
| [15-idioms.cpp](../../06-cpp/15-idioms.cpp) (literate) | [15](../../06-cpp/15-idioms.md) | pimpl, type erasure with SBO, policies, strong types, scope guard, passkey |
| [16_coroutines](16_coroutines.cpp) | [16](../../06-cpp/16-coroutines-and-modules.md) | generator, task with symmetric transfer, event-loop-resumed "DMA" awaiter, frame elision |
| [17_feature_report](17_feature_report.cpp) | [17](../../06-cpp/17-standards-cpp11-to-cpp26.md) | which C++20/23/26 features your compiler and library really provide |

**Literate pages.** Pages 03, 05, 10, 11, 12 and 15 are written as C++ files in [`06-cpp/`](../../06-cpp/), each both the page and its lab: `//!` lines are the page's markdown, code between them is shown on the page *and* compiled, and `//@ hide` … `//@ show` keeps includes and the test `main()` off the page. `python3 tools/literate.py` regenerates the `.md` files (never edit those by hand), and `tools/check.py` fails if one is stale. CMake picks up `06-cpp/NN-*.cpp` automatically, so these pages run in `ctest` like the other labs (test names like `cpp_12_stl_internals`).

How to use them: read the page, answer the lab's "predict before running" questions on the page, then run the lab and explain every line of output. Change one thing at a time (remove a `noexcept`, an `alignas`, a `std::move`) and predict the new output before rebuilding.
