//! ---
//! title: "STL internals"
//! tier: core
//! crash: 1w
//! roles: [all]
//! status: draft         # stub → p0 → draft → reviewed
//! recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
//! last_tested: null
//! last_verified: null   # for industry facts
//! ---

//@ hide
// This file is the page AND the lab: tools/literate.py turns the //! lines into
// 12-stl-internals.md, and CMake (labs/cpp) builds and runs it as a test.
//   g++ -std=c++23 -O2 -pthread 06-cpp/12-stl-internals.cpp -latomic && ./a.out
#include <cstdint>
#include <iterator>
#include <algorithm>
#include <cstdlib>
#include <deque>
#include <map>
#include <memory>
#include <memory_resource>
#include <new>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../labs/cpp/lab.hpp"

static int g_news = 0;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
#pragma GCC diagnostic pop
//@ show

//!
//! # STL internals
//!
//! > **Prereqs:** [value categories and move](04-value-categories-and-move.md), [caches](../02-computer-architecture/05-caches.md), [hashing](../07-dsa/05-hashing.md), [trees and heaps](../07-dsa/08-trees-and-heaps.md) · **Home of:** how standard containers are built, growth and amortised cost, iterator invalidation, hash tables and load factor, red-black trees and node handles, SSO, allocators and PMR, algorithm complexity guarantees, choosing a container · **Used by:** coding rounds, [systems coding bank](../18-interview/04-systems-coding-bank.md), [system data structures](../07-dsa/14-system-data-structures.md)
//!
//! ## ⚡ 2-minute version
//! <!-- p0:start -->
//! **TL;DR**
//! - `vector` is three pointers (begin, end, capacity end) to one contiguous heap block. It grows geometrically (×2 in libstdc++/libc++, ×1.5 in MSVC), so `push_back` is **amortised O(1)**; growth relocates elements (moves only if the move constructor is `noexcept`) and **invalidates every iterator, pointer and reference**.
//! - `unordered_map` is an array of buckets pointing into linked **nodes**: O(1) average, but each lookup is a hash plus pointer chasing. Rehashing (when size/buckets exceeds `max_load_factor`, default 1.0) invalidates iterators but **not references** to elements. Open-addressing tables (Abseil Swiss tables, `boost::unordered_flat_map`) are usually 2–3× faster.
//! - `map`/`set` are **red-black trees**: ordered, O(log n), stable iterators, one heap node per element (poor cache behaviour). `map[key]` **inserts** a default value if the key is missing.
//! - `std::string` stores short strings **inside the object** (SSO): up to 15 chars in libstdc++ (32-byte object), 22 in libc++ (24 bytes). No allocation for short strings.
//! - Allocators decide where memory comes from; **PMR** (`std::pmr::vector` with a `monotonic_buffer_resource`) lets you put a container in an arena chosen at run time without changing its element type.
//!
//! **Must-know numbers**
//! - 1,000 `push_back`s without `reserve`: 11 reallocations (capacity 1, 2, 4, …, 1024).
//! - Per-element overhead: `vector` 0 (plus up to 2× slack); `list` 16 B (two pointers) + allocator header; `map`/`set` ~32 B (3 pointers + colour) + header; `unordered_map` ~8–16 B per node + ~8 B per bucket.
//!
//! <details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>
//!
//! 1. *Implement `vector::push_back`.* — If `size == capacity`, allocate raw storage for 2×capacity (`operator new`, no constructors), construct the new element first (the argument may alias an existing element), move-or-copy existing elements with placement new and `std::move_if_noexcept`, destroy the old ones, free the old block, update pointers; on exception, destroy what was built and free the new block (strong guarantee). Otherwise construct in place at `end`. (Code below.)
//! 2. *When are vector iterators invalidated?* — All of them on reallocation (any insertion past capacity, `reserve`, `shrink_to_fit`). Without reallocation, `insert`/`erase` invalidate from the position onward; `push_back` invalidates only `end()`.
//! 3. *unordered_map vs map vs sorted vector?* — unordered_map: O(1) average, unordered, nodes and pointer chasing. map: O(log n), ordered, stable iterators, nodes. Sorted vector (or C++23 `flat_map`): O(log n) lookups with binary search on contiguous memory, much faster to iterate and look up, O(n) inserts. For read-mostly data, the sorted vector usually wins.
//!
//! </details>
//! <!-- p0:end -->
//!
//! ---
//!
//! ## Why it exists
//!
//! Using the standard library well means knowing its costs: when containers allocate, when iterators and pointers become invalid, how hash tables behave as they fill, how much memory each element really takes, and which container fits an access pattern. These details come up constantly in C++ interviews ("implement a vector", "why did my iterator crash?", "why is this map lookup slow?") and in performance work, where the wrong container (a `std::map` of a million small entries, an `unordered_map<int, int>` with dense keys) can cost more than any algorithmic tweak.
//!
//! ## Mental model
//!
//! ```
//!  vector<T>   [begin | end | cap] ──► heap: [e0 e1 e2 e3 · · · ·]          contiguous: prefetch- and SIMD-friendly
//!  deque<T>    [map ptr | start it | finish it] ──► map: [*][*][*] ──► fixed-size blocks of elements
//!  list<T>     ⇄ [prev|next|e] ⇄ [prev|next|e] ⇄ ...                           one allocation per element
//!  map<K,V>             [B: k|v]                                                red-black tree, one node per element
//!                      /        \                                               (balanced: height ≤ 2 log n)
//!               [R: k|v]        [R: k|v]
//!  unordered_map<K,V>  buckets: [ ][•][ ][•][•]...      load factor = size / bucket_count
//!                                   │     │  └► [h|k|v] → [h|k|v]               chained nodes
//! ```
//!
//! Analogy: a vector is a row of lockers, replaced by a bigger row when full (everyone's locker number changes); a list is lockers scattered around the building with notes pointing to the next; a hash map is a wall of pigeonholes chosen by a formula; a tree map is a sorted filing cabinet.
//!
//! **Where the analogy breaks:** implementations differ in growth factors, SSO sizes, deque block sizes and hash-table layouts between libstdc++ (GCC), libc++ (Clang/Apple) and MSVC STL. The standard specifies complexity and invalidation, not layout.
//!
//! ## Core concepts
//!
//! ### 1. The containers at a glance
//!
//! | Container | Structure | Lookup | Insert/erase | Iterators stable? | Notes |
//! |---|---|---|---|---|---|
//! | `array<T,N>` | inline fixed array | O(1) index | — | yes | no heap |
//! | `vector<T>` | contiguous, geometric growth | O(1) index | O(1) amortised at end, O(n) middle | no (realloc) | the default |
//! | `inplace_vector<T,N>` (C++26) | fixed capacity, inline | O(1) | O(1) at end | until erase | no heap, like `llvm::SmallVector` without spill |
//! | `deque<T>` | blocks + map of block pointers | O(1) index | O(1) both ends | refs yes at ends, iterators no | not contiguous |
//! | `list<T>` / `forward_list<T>` | doubly / singly linked nodes | O(n) | O(1) with iterator, `splice` | yes | slow to traverse |
//! | `map`/`set` (+`multi`) | red-black tree | O(log n) | O(log n) | yes | ordered |
//! | `unordered_map`/`set` | buckets + chained nodes | O(1) avg, O(n) worst | O(1) avg | refs yes, iterators no on rehash | unordered |
//! | `flat_map`/`flat_set` (C++23) | sorted vector(s) | O(log n) | O(n) | no | fast lookups and iteration |
//! | `priority_queue` | binary heap in a vector | O(1) top | O(log n) | — | adaptor |
//! | `stack`, `queue` | adaptors over `deque` by default | — | O(1) | — | |
//!
//! ### 2. `std::vector` from the inside
//!
//! A vector holds three pointers: `begin`, `end` (one past the last element) and `end_of_storage`. `size() = end - begin`, `capacity() = end_of_storage - begin`.
//!
//! **Growth.** When full, it allocates a bigger block, relocates the elements and frees the old block. Growing by a constant factor *k* makes `push_back` amortised O(1): to reach n elements, the total number of element relocations is n/k + n/k² + … < n/(k−1). With ×2: fewer than n relocations in total, i.e. at most one per element on average. Growing by a constant amount (+10) would make it O(n) per push. ×1.5 wastes less memory and, in theory, lets freed blocks be reused by later growth; ×2 does fewer reallocations.
//!
//! **Relocation uses `std::move_if_noexcept`:** elements are moved if their move constructor is `noexcept` (or they aren't copyable), otherwise copied, so a throwing move can't leave the vector half-moved and the strong guarantee holds ([error handling](02-error-handling.md)). For trivially copyable types, implementations use `memmove`.
//!
//! **Raw storage and placement new.** Capacity beyond `size()` is uninitialised memory, not default-constructed objects. Elements are created with placement new (`::new (p) T(args...)`, or `std::construct_at`) and destroyed explicitly (`std::destroy_at`).
//!

template <class T>
class MiniVec {
 public:
  MiniVec() = default;
  ~MiniVec() { clear(); ::operator delete(data_); }
  MiniVec(const MiniVec&) = delete;
  MiniVec& operator=(const MiniVec&) = delete;

  std::size_t size() const { return size_; }
  std::size_t capacity() const { return cap_; }
  T& operator[](std::size_t i) { return data_[i]; }
  T* begin() { return data_; }
  T* end() { return data_ + size_; }

  void reserve(std::size_t n) {
    if (n <= cap_) return;
    T* fresh = static_cast<T*>(::operator new(n * sizeof(T)));   // raw storage, no constructors
    std::size_t built = 0;
    try {
      for (; built < size_; ++built)                                // move if noexcept, else copy
        ::new (fresh + built) T(std::move_if_noexcept(data_[built]));
    } catch (...) {                                                 // strong guarantee: undo, rethrow
      std::destroy_n(fresh, built);
      ::operator delete(fresh);
      throw;
    }
    std::destroy_n(data_, size_);
    ::operator delete(data_);
    data_ = fresh;
    cap_ = n;
  }
  template <class... Args>
  T& emplace_back(Args&&... args) {
    if (size_ == cap_) {
      // Build the new element first: args may alias an element we're about to move.
      std::size_t new_cap = cap_ ? cap_ * 2 : 1;
      T* fresh = static_cast<T*>(::operator new(new_cap * sizeof(T)));
      try { ::new (fresh + size_) T(std::forward<Args>(args)...); }
      catch (...) { ::operator delete(fresh); throw; }
      std::size_t built = 0;
      try {
        for (; built < size_; ++built) ::new (fresh + built) T(std::move_if_noexcept(data_[built]));
      } catch (...) {
        std::destroy_n(fresh, built);
        std::destroy_at(fresh + size_);
        ::operator delete(fresh);
        throw;
      }
      std::destroy_n(data_, size_);
      ::operator delete(data_);
      data_ = fresh;
      cap_ = new_cap;
    } else {
      ::new (data_ + size_) T(std::forward<Args>(args)...);
    }
    return data_[size_++];
  }
  void push_back(const T& v) { emplace_back(v); }
  void push_back(T&& v) { emplace_back(std::move(v)); }
  void pop_back() { std::destroy_at(data_ + --size_); }
  void clear() { std::destroy_n(data_, size_); size_ = 0; }

 private:
  T* data_ = nullptr;
  std::size_t size_ = 0, cap_ = 0;
};

//!
//! The subtle case is `v.push_back(v[0])` when the vector is full: the argument refers into the old buffer, so the new element must be constructed before the old elements are moved away. The lab tests exactly that.
//!
//! **Using it well:**
//! - `reserve(n)` when you know the size: one allocation, and pointers stay valid while `size() <= n`.
//! - `emplace_back(args...)` constructs in place; `push_back(T{...})` constructs a temporary then moves it. For cheap-to-move types the difference is small; `emplace_back` can call `explicit` constructors, which is occasionally a trap.
//! - `shrink_to_fit()` is a non-binding request; `clear()` keeps the capacity.
//! - Erase with `std::erase_if(v, pred)` (C++20) or the erase–remove idiom: O(n) total, versus O(n²) for erasing one element at a time in a loop.
//! - `vector<bool>` is a specialisation storing bits; `v[i]` returns a proxy object, not `bool&`, and it isn't a real container. Use `vector<char>` or `std::bitset`/`boost::dynamic_bitset` deliberately.
//!
//! ### 3. Iterator invalidation
//!
//! | Container | Insertion | Erasure |
//! |---|---|---|
//! | `vector`, `string` | if reallocation: **all**; else from the insertion point onward (incl. `end()`) | from the erased element onward |
//! | `deque` | at either end: all iterators, **no references**; in the middle: all | at either end: only the erased element (and `end()` at the back); in the middle: all |
//! | `list`, `forward_list` | none | only the erased element |
//! | `map`, `set` (tree) | none | only the erased element |
//! | `unordered_*` | if rehash: all **iterators**, no references or pointers; else none | only the erased element |
//! | `flat_map`/`flat_set` | all | all from the point onward |
//!
//! Three bugs from this table: holding a pointer into a vector across `push_back`; erasing in a loop without using the iterator returned by `erase`; iterating an `unordered_map` while inserting into it.
//!

template <class T, class Pred>
void erase_where(std::vector<T>& v, Pred should_drop) {
  for (auto it = v.begin(); it != v.end();)
    it = should_drop(*it) ? v.erase(it) : std::next(it);   // erase returns the next valid iterator
}

//!
//! ### 4. `deque` and `list`
//!
//! `deque` keeps a **map** (array) of pointers to fixed-size blocks (512 bytes in libstdc++). Adding at either end fills or adds a block, so elements never move: references to them stay valid, but iterators (which reference the map) don't. Indexing is O(1) with two indirections. It's the default container for `std::queue` and `std::stack`.
//!
//! `list` allocates a node per element with `prev`/`next` pointers. It's the only container where `splice` moves elements between lists in O(1) and iterators are never invalidated except for erased elements, which matters for LRU caches (`list` + `unordered_map` of iterators, [system data structures](../07-dsa/14-system-data-structures.md)). Traversal is a chain of cache misses, so it loses to `vector` for almost everything else, even insertion in the middle for small n.
//!
//! ### 5. `std::unordered_map`
//!
//! The standard's requirements (stable references across rehash, bucket interface, O(1) average) essentially force **separate chaining with nodes**. libstdc++ stores all nodes in one singly linked list; each bucket points to the node *before* its first element, and nodes cache the hash for non-trivial keys.
//!
//! - **Lookup:** hash the key, reduce modulo the bucket count (libstdc++ uses prime bucket counts), follow the bucket's chain comparing keys. That's at least one dependent cache miss for the bucket, one per node visited.
//! - **Load factor** = `size() / bucket_count()`. When an insert would exceed `max_load_factor()` (default 1.0), the table **rehashes** to roughly double the buckets: O(n), and all iterators are invalidated. Nodes don't move, so references and pointers to elements stay valid (the lab keeps a reference across 999 inserts). `reserve(n)` sizes the buckets up front.
//! - **Hash quality:** `std::hash<int>` is the identity in libstdc++. That's fine with prime bucket counts, but terrible for power-of-two tables or for keys that are all multiples of the bucket count. Adversarial keys can force O(n) chains (hash-flooding DoS).
//! - **Heterogeneous lookup:** `unordered_map<std::string, V, Hash, std::equal_to<>>` with a hash that has `using is_transparent = void;` can `find(std::string_view)` without building a temporary `std::string` (C++20). For `map`, use `std::less<>`.
//!
//! **Open addressing** stores entries directly in one array and probes neighbouring slots on collision. Google's **Swiss table** (`absl::flat_hash_map`) keeps a separate array of 1-byte control tags (7 bits of the hash) and checks 16 tags at once with SIMD, so most lookups touch one cache line of tags and one of entries. It's typically 2–3× faster and much smaller than `std::unordered_map`, at the cost of no reference stability (elements move on rehash).
//!
//! ### 6. `std::map` and `std::set`
//!
//! Red-black trees: balanced binary search trees with each node coloured red or black so the longest path is at most twice the shortest, giving O(log n) operations with O(1) rotations per insert or erase. One heap node per element holding three pointers (parent, left, right), a colour and the value.
//!
//! - **Ordered:** in-order iteration, `lower_bound`/`upper_bound`/`equal_range` for range queries, first/last element in O(1).
//! - **Stable:** inserting or erasing never invalidates other iterators.
//! - **`operator[]` inserts** a value-initialised element if the key is missing, and needs a default-constructible `V`. Use `find`/`contains` (C++20) to look up, `try_emplace` to insert only if absent (doesn't move from its arguments if the key exists), `insert_or_assign` to overwrite.
//! - **Node handles** (C++17): `auto nh = m.extract(key); nh.key() = new_key; m.insert(std::move(nh));` changes a key, or moves an element between maps, without reallocating. `merge` splices whole maps.
//!
//! ### 7. `std::string` and small-string optimisation
//!
//! | Library | `sizeof(std::string)` | Inline capacity |
//! |---|---|---|
//! | libstdc++ (GCC ≥ 5) | 32 | 15 chars |
//! | libc++ (Clang/Apple) | 24 | 22 chars |
//! | MSVC STL | 32 | 15 chars |
//!
//! A short string's characters live in a buffer inside the object (the lab checks that `data()` points into the object), so creating, copying and destroying short strings never allocates. Moving a short string copies its bytes (and the moved-from string may still hold them). Prefer `std::string_view` for read-only parameters: no copy, no allocation, works with literals and substrings, but it doesn't own anything and isn't null-terminated.
//!
//! ### 8. Allocators and PMR
//!
//! Every container takes an allocator type parameter that provides `allocate(n)`/`deallocate(p, n)`. Classic allocators are part of the container's type, so `vector<int, ArenaAlloc>` and `vector<int>` are different types and functions must be templated to accept both.
//!
//! **Polymorphic memory resources** (C++17, `<memory_resource>`) fix that: `std::pmr::vector<T>` is `vector<T, std::pmr::polymorphic_allocator<T>>`, which forwards to a `std::pmr::memory_resource*` chosen at run time.
//!
//! | Resource | Behaviour | Use |
//! |---|---|---|
//! | `monotonic_buffer_resource` | bump pointer into a buffer; `deallocate` is a no-op; frees everything at once | per-request, per-frame, per-compilation-pass scratch |
//! | `unsynchronized_pool_resource` | pools of fixed-size blocks, single-threaded | many small allocations of a few sizes |
//! | `synchronized_pool_resource` | same, thread-safe | |
//! | `null_memory_resource()` | throws on any allocation | upstream of a fixed buffer, to prove nothing hits the heap |
//! | `new_delete_resource()` | the global heap | default |
//!

std::size_t pmr_demo() {
  std::byte buffer[16 * 1024];
  std::pmr::monotonic_buffer_resource arena(buffer, sizeof buffer, std::pmr::null_memory_resource());
  std::pmr::vector<int> tiles(&arena);            // all memory from the stack buffer
  tiles.assign(256, 1);
  std::pmr::string name("a long name that would normally allocate on the heap", &arena);
  return tiles.size() + name.size();              // everything freed at once with the arena
}

//!
//! Costs: one virtual call per allocation and an extra pointer per container. Benefits: allocation becomes a pointer bump, related data ends up contiguous, and freeing a whole phase's data is free. The lab builds a vector and a long string with zero global heap allocations.
//!
//! ### 9. Algorithms and their guarantees
//!
//! | Algorithm | Complexity | Implementation |
//! |---|---|---|
//! | `sort` | O(n log n) worst case (since C++11) | introsort: quicksort, switching to heapsort at depth 2 log n, insertion sort for small ranges |
//! | `stable_sort` | O(n log n) with extra memory, O(n log² n) without | merge sort |
//! | `partial_sort` (top k) | O(n log k) | heap |
//! | `nth_element` | O(n) average | introselect |
//! | `lower_bound` / `binary_search` | O(log n) | needs a sorted range |
//! | `unique`, `remove_if` | O(n) | compact in place; pair with `erase` |
//! | `make_heap` / `push_heap` / `pop_heap` | O(n) / O(log n) | binary heap |
//!
//! Use `nth_element` for medians and percentiles (latency p99), `partial_sort` for top-k, and sorted vectors with `lower_bound` instead of `map` for read-heavy lookup tables. Ranges versions (`std::ranges::sort(v)`) take whole ranges and projections ([modern library](13-modern-library.md)).
//!
//! ### 10. Choosing a container
//!
//! | Need | Choose |
//! |---|---|
//! | a sequence, any size | `vector` (always the first candidate) |
//! | small, usually ≤ N elements | `inplace_vector`/`llvm::SmallVector`/`absl::InlinedVector` |
//! | push/pop at both ends | `deque` (or a ring buffer) |
//! | stable addresses for elements in a growing collection | `deque` (push at ends), `list`, or `vector<unique_ptr<T>>` |
//! | key → value, hot lookups | `absl::flat_hash_map` / `boost::unordered_flat_map`; `std::unordered_map` with `reserve` |
//! | ordered keys, frequent inserts, range queries | `map` |
//! | ordered keys, built once, read many times | sorted `vector` / `flat_map` |
//! | dense integer keys | `vector` indexed by key |
//! | LRU cache | `list` + `unordered_map<Key, list::iterator>` |
//! | top-k / scheduling by priority | `priority_queue` |
//!
//! ### Running example: tile descriptors for a GEMM schedule
//!

struct TileDesc { std::uint64_t addr; std::uint32_t rows, cols; };
TileDesc make_desc(int t) { return {static_cast<std::uint64_t>(t) * 4096, 64, 64}; }

const TileDesc& build_and_lookup(std::vector<TileDesc>& tiles, int num_tiles, int id) {
  tiles.reserve(num_tiles);                 // one allocation; pointers stay valid while filling
  for (int t = 0; t < num_tiles; ++t) tiles.push_back(make_desc(t));
  // lookup by tile ID: IDs are dense 0..num_tiles-1, so the vector IS the map
  return tiles[id];                         // one load
  // versus std::unordered_map<int, TileDesc>: hash + bucket load + node load (+ allocation per tile)
}

//!
//! For a compiler's symbol table keyed by name with lots of lookups, a Swiss table with heterogeneous `string_view` lookup; for an op registry built once at start-up and only read, a sorted `vector<pair<string_view, OpInfo>>` with `lower_bound`.
//!
//! ### 🔬 P2: Implementation details
//!
//! **Library hardening.** `-D_GLIBCXX_ASSERTIONS` (libstdc++) and libc++'s hardening modes (`_LIBCPP_HARDENING_MODE`) add cheap bounds checks to `operator[]`, `front()`, `back()`, iterator dereference and more, catching out-of-bounds bugs in production at a few percent cost. `-D_GLIBCXX_DEBUG` is the full debug mode (checked iterators, invalidation detection) and changes the ABI. C++26 standardises a hardened library mode.
//!
//! **`std::function`, `std::any` and `std::variant` sizes.** libstdc++: `function` 32 B with a 16-byte inline buffer; `any` 16 B with an 8-byte buffer; `variant<A, B>` is max(size) + index, no heap. Small-buffer sizes differ by library ([lambdas](07-lambdas.md), [idioms](15-idioms.md)).
//!
//! **Why `unordered_map` can't be a Swiss table.** The standard requires reference stability across rehash, the bucket API (`bucket(key)`, `begin(n)`) and that erase never invalidates other elements, which together rule out open addressing. That's why the fast tables live outside `std`.
//!
//! **`std::hive` (C++26).** A bucket-array container with stable references, O(1) insert and erase that reuse freed slots, and skip fields for fast iteration over sparse elements (from game engines: particles, entities).
//!
//! **Growth and allocators.** jemalloc/tcmalloc round requests up to size classes, so a vector growing ×2 often gets slack for free; `malloc_usable_size` reveals it. Some libraries (folly::fbvector) use ×1.5 and ask the allocator for the real size.
//!
//! ## In my work
//!
//! Compiler and runtime code chooses containers deliberately. LLVM/MLIR avoid `std::map` and `std::unordered_map` in hot code and use `SmallVector` (inline storage for the common small case), `DenseMap` (open addressing with special empty/tombstone keys), `StringMap` (keys stored inline with the entry) and `SetVector` (a vector plus a set, for deterministic iteration order, which matters because compiler output must not depend on pointer hashing). Per-pass allocations often go through a `BumpPtrAllocator`, which is the same idea as `monotonic_buffer_resource`. In runtimes, buffer pools and kernel caches are hash maps keyed by shape/dtype tuples, so a good combined hash and heterogeneous lookup matter.
//!
//! Prompts:
//! - Which containers suit host-side runtime structures (buffer pools, kernel caches keyed by shape, command lists), and why?
//! - Why does LLVM care about deterministic iteration order, and which containers break it?
//!
//! ## Across the industry
//!
//! | Need | Standard | Faster alternatives |
//! |---|---|---|
//! | Hash map | `unordered_map` | `absl::flat_hash_map`, `boost::unordered_flat_map`, `llvm::DenseMap`, `ankerl::unordered_dense` |
//! | Small vector | `vector` | `llvm::SmallVector`, `absl::InlinedVector`, `boost::small_vector`, `std::inplace_vector` (C++26) |
//! | Sorted map, read-heavy | `map` | `std::flat_map` (C++23), sorted vector |
//! | String building | `string` + `+=` | `std::format`, `fmt`, `llvm::raw_string_ostream` |
//! | Arena allocation | `pmr::monotonic_buffer_resource` | `llvm::BumpPtrAllocator`, `google::protobuf::Arena` |
//!
//! Other languages: Rust's `Vec` (×2 growth) and `HashMap` (a SwissTable port, `hashbrown`), Python's `list` (over-allocates ~1.125×) and `dict` (open addressing with a compact insertion-ordered entry array), Java's `ArrayList` (×1.5) and `HashMap` (chaining that turns long chains into trees).
//!
//! ## Gotchas
//!
//! - Holding pointers, references or iterators into a vector across `push_back`/`insert`.
//! - Erasing while iterating without using `erase`'s return value.
//! - `map[key]` inserting by accident (and failing to compile for const maps).
//! - Iterating an `unordered_map` while inserting (rehash invalidates the iterator).
//! - `unordered_map<int, ...>` with clustered keys and a power-of-two custom table: collisions.
//! - `vector<bool>` proxies: `auto x = v[i];` is not a `bool`.
//! - `std::sort` with a comparator that isn't a strict weak ordering (`<=` instead of `<`): UB, often a crash.
//! - `remove_if` without `erase` leaves the vector the same size.
//! - `string_view` to a temporary `std::string`: dangling.
//! - `reserve` vs `resize`: `reserve` changes capacity only; indexing past `size()` is UB.
//!

//@ hide
struct Tracked {
  static inline int alive = 0, copies = 0, moves = 0;
  int v;
  explicit Tracked(int x) : v(x) { ++alive; }
  Tracked(const Tracked& o) : v(o.v) { ++copies; ++alive; }
  Tracked(Tracked&& o) noexcept : v(o.v) { ++moves; ++alive; }
  ~Tracked() { --alive; }
};
struct ThrowingMove {                       // move not noexcept → vector must copy
  static inline int copies = 0;
  int v;
  explicit ThrowingMove(int x) : v(x) {}
  ThrowingMove(const ThrowingMove& o) : v(o.v) { ++copies; }
  ThrowingMove(ThrowingMove&& o) : v(o.v) {}
};

struct StringHash {                          // transparent: lets find() take string_view
  using is_transparent = void;
  std::size_t operator()(std::string_view s) const { return std::hash<std::string_view>{}(s); }
};

int main() {
  lab::section("MiniVec: growth, moves, destruction");
  {
    MiniVec<Tracked> v;
    std::vector<std::size_t> caps;
    for (int i = 0; i < 8; ++i) { v.emplace_back(i); if (caps.empty() || caps.back() != v.capacity()) caps.push_back(v.capacity()); }
    CHECK((caps == std::vector<std::size_t>{1, 2, 4, 8}));
    CHECK(Tracked::moves == 1 + 2 + 4 && Tracked::copies == 0);   // relocations on growth
    v.push_back(v[0]);                         // full: grows while copying one of its own elements
    CHECK(v.capacity() == 16 && v.size() == 9 && v[8].v == 0 && Tracked::copies == 1);
    v.pop_back();
    CHECK(Tracked::alive == 8);
  }
  CHECK(Tracked::alive == 0);
  {
    MiniVec<ThrowingMove> v;
    for (int i = 0; i < 5; ++i) v.emplace_back(i);
    CHECK(ThrowingMove::copies == 1 + 2 + 4);  // copies instead of moves on growth
  }

  lab::section("std::vector growth and invalidation");
  std::vector<int> sv;
  std::size_t last = sv.capacity();
  int reallocs = 0;
  for (int i = 0; i < 1000; ++i) { sv.push_back(i); if (sv.capacity() != last) { ++reallocs; last = sv.capacity(); } }
  std::printf("  1000 push_backs: %d reallocations, final capacity %zu\n", reallocs, sv.capacity());
  CHECK(reallocs == 11);                       // 1,2,4,...,1024 with libstdc++'s ×2
  std::vector<int> w{1, 2, 3};
  w.shrink_to_fit();
  const int* before = w.data();
  w.push_back(4);                              // capacity 3 → reallocation
  CHECK(w.data() != before);                   // every old pointer/iterator is now dangling
  w.reserve(100);
  before = w.data();
  for (int i = 0; i < 50; ++i) w.push_back(i);
  CHECK(w.data() == before);                   // within reserved capacity: stable

  lab::section("erasing correctly");
  std::vector<int> e{1, 2, 3, 4, 5, 6};
  for (auto it = e.begin(); it != e.end();) it = (*it % 2 == 0) ? e.erase(it) : it + 1;
  CHECK((e == std::vector<int>{1, 3, 5}));
  std::vector<int> e2{1, 2, 3, 4, 5, 6};
  e2.erase(std::remove_if(e2.begin(), e2.end(), [](int x) { return x % 2 == 0; }), e2.end());  // O(n)
  std::erase_if(e, [](int x) { return x > 2; });                                               // C++20
  CHECK((e2 == std::vector<int>{1, 3, 5}) && (e == std::vector<int>{1}));

  lab::section("the snippets above");
  std::vector<int> odd{1, 2, 3, 4, 5};
  erase_where(odd, [](int x) { return x % 2 == 0; });
  CHECK((odd == std::vector<int>{1, 3, 5}));
  int heap_now = g_news;
  CHECK(pmr_demo() == 256 + 52 && g_news == heap_now);
  std::vector<TileDesc> tiles;
  CHECK(build_and_lookup(tiles, 100, 7).addr == 7 * 4096);

  lab::section("unordered_map: buckets, rehash, stable references");
  std::unordered_map<int, std::string> um;
  um.emplace(0, "zero");
  std::string& ref = um.at(0);
  auto buckets0 = um.bucket_count();
  for (int i = 1; i < 1000; ++i) um.emplace(i, "v");
  std::printf("  buckets: %zu → %zu, load factor %.2f (max %.1f)\n", buckets0, um.bucket_count(), um.load_factor(), um.max_load_factor());
  CHECK(um.bucket_count() > buckets0 && um.load_factor() <= um.max_load_factor());
  CHECK(ref == "zero");                        // rehash moved buckets, not nodes: reference still valid
  std::unordered_map<int, int> reserved;
  reserved.reserve(1000);
  auto b = reserved.bucket_count();
  for (int i = 0; i < 1000; ++i) reserved[i] = i;
  CHECK(reserved.bucket_count() == b);         // no rehash after reserve

  lab::section("map: ordered, operator[] inserts, node handles");
  std::map<std::string, int> m{{"b", 2}, {"a", 1}};
  CHECK(m.begin()->first == "a");
  int x = m["zzz"];                            // inserts a default 0!
  CHECK(x == 0 && m.size() == 3);
  CHECK(!m.contains("q") && m.find("q") == m.end());  // lookups that don't insert
  auto [it, inserted] = m.try_emplace("a", 100);      // doesn't overwrite
  CHECK(!inserted && it->second == 1);
  auto node = m.extract("b");                         // change a key without reallocating
  node.key() = "c";
  m.insert(std::move(node));
  CHECK(m.contains("c") && !m.contains("b"));

  lab::section("heterogeneous lookup (C++20 unordered)");
  std::unordered_map<std::string, int, StringHash, std::equal_to<>> ops{{"matmul", 1}, {"conv2d", 2}};
  int allocs = g_news;
  std::string_view key = "conv2d";
  CHECK(ops.find(key)->second == 2);
  CHECK(g_news == allocs);                     // no temporary std::string built

  lab::section("small string optimisation");
  std::string s_short = "tile";
  std::string s_long(64, 'x');
  auto inside = [](const std::string& s) {
    auto p = reinterpret_cast<const char*>(s.data());
    auto o = reinterpret_cast<const char*>(&s);
    return p >= o && p < o + sizeof(s);
  };
  std::printf("  sizeof(std::string)=%zu, empty capacity=%zu\n", sizeof(std::string), std::string{}.capacity());
  CHECK(inside(s_short) && !inside(s_long));
  CHECK(std::string{}.capacity() == 15);       // libstdc++: 15 chars + NUL in the object

  lab::section("deque: references survive push_back, iterators don't");
  std::deque<int> dq{1, 2, 3};
  int& front_ref = dq.front();
  for (int i = 0; i < 10'000; ++i) dq.push_back(i);
  CHECK(front_ref == 1);

  lab::section("PMR: an arena with no heap allocations");
  std::byte buffer[16 * 1024];
  std::pmr::monotonic_buffer_resource arena(buffer, sizeof buffer, std::pmr::null_memory_resource());
  int heap_before = g_news;
  {
    std::pmr::vector<int> tiles(&arena);
    tiles.reserve(256);
    for (int i = 0; i < 256; ++i) tiles.push_back(i);
    std::pmr::string name("a long name that would normally allocate on the heap", &arena);
    CHECK(tiles.back() == 255 && name.size() > 15);
  }
  CHECK(g_news == heap_before);                // everything came from the stack buffer

  lab::section("vector<bool> is not a container of bool");
  std::vector<bool> bits(10);
  auto proxy = bits[3];                        // a proxy object, not bool&
  proxy = true;
  CHECK(bits[3] && !(std::is_same_v<decltype(proxy), bool>));

  return lab::finish();
}
//@ show

//! ## Lab
//!
//! **This page is the lab.** It's generated from [`12-stl-internals.cpp`](12-stl-internals.cpp), and every code block above is compiled from that file. Its hidden `main()` tests `MiniVec` (growth, `move_if_noexcept`, the strong guarantee, self-aliasing `push_back`), counts `std::vector` reallocations, checks invalidation and stability, erase patterns, `unordered_map` rehashing with a surviving reference, `map` insertion traps and node handles, allocation-free heterogeneous lookup, SSO, `deque` reference stability, a PMR arena with zero heap allocations, and the `vector<bool>` proxy.
//!
//! Predict before running:
//! 1. Change `MiniVec` growth to `cap_ + 4`. How many relocations for 1,000 `emplace_back`s?
//! 2. Construct the new element *after* relocating in `emplace_back`. Which check fails under ASan, and why?
//! 3. Set `um.max_load_factor(0.25)` before inserting. How many buckets at the end?
//!
//! ## Recall
//! - Q:: Amortised cost of vector::push_back, and why? ;; A:: O(1): geometric growth means total relocations for n pushes are under n/(k−1).
//! - Q:: When are vector iterators invalidated? ;; A:: All on reallocation; otherwise insert/erase invalidate from the position onward (push_back only end()).
//! - Q:: Why must push_back construct the new element before relocating the old ones? ;; A:: The argument may refer to an element of the same vector (v.push_back(v[0])), which relocation would move or destroy.
//! - Q:: What does std::move_if_noexcept do in vector growth? ;; A:: Moves elements if their move constructor is noexcept (or they aren't copyable), otherwise copies, preserving the strong guarantee.
//! - Q:: What is a hash table's load factor and what happens when it exceeds the maximum? ;; A:: size ÷ bucket_count; the table rehashes into more buckets (O(n)), invalidating iterators but not references in std::unordered_map.
//! - Q:: Why is std::unordered_map slower than absl::flat_hash_map? ;; A:: Node-based chaining: an allocation per element and pointer chasing per lookup; Swiss tables use open addressing with SIMD-probed control bytes in contiguous arrays.
//! - Q:: Data structure behind std::map, and its complexity? ;; A:: A red-black tree: O(log n) lookup/insert/erase, ordered, stable iterators, one node per element.
//! - Q:: What does `m[key]` do if key is missing from a std::map? ;; A:: Inserts a value-initialised element and returns a reference to it.
//! - Q:: What is SSO and its size in libstdc++ and libc++? ;; A:: Small string optimisation: short strings stored inside the object; 15 chars (32-byte string) in libstdc++, 22 (24-byte string) in libc++.
//! - Q:: Which operations invalidate deque references? ;; A:: Insertion or erasure in the middle; push/pop at the ends keep references to other elements valid (iterators are invalidated by insertion).
//! - Q:: What does PMR provide? ;; A:: Polymorphic memory resources: containers that take a run-time memory_resource* (arena, pool) without changing their type.
//! - Q:: What is a monotonic_buffer_resource? ;; A:: A bump allocator over a buffer: deallocate is a no-op and everything is freed at once when the resource is destroyed.
//! - Q:: Complexity guarantee of std::sort and how it's achieved? ;; A:: O(n log n) worst case via introsort: quicksort that falls back to heapsort at a depth limit, plus insertion sort for small ranges.
//! - Q:: What's the erase-remove idiom and its C++20 replacement? ;; A:: v.erase(std::remove_if(...), v.end()) compacts then truncates in O(n); C++20 std::erase_if(v, pred).
//!
//! ## You can now…
//! - [ ] Implement a vector with correct growth, relocation and exception safety
//! - [ ] State iterator invalidation rules for every standard container
//! - [ ] Explain unordered_map's structure, load factor and rehashing, and why open addressing is faster
//! - [ ] Explain red-black trees, map's operator[] trap and node handles
//! - [ ] Explain SSO and when strings allocate
//! - [ ] Use PMR arenas and explain their costs
//! - [ ] Choose a container for a given access pattern and justify it with costs
//!
//! ## References
//! - N. Josuttis, *The C++ Standard Library* (2nd ed.)
//! - cppreference: Containers library (iterator invalidation table), std::pmr
//! - Abseil: "Swiss Tables Design Notes"; LLVM Programmer's Manual: "Picking the Right Data Structure for a Task"
