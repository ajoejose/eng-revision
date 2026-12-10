// Lab for 06-cpp/12-stl-internals.md
// A mini vector, growth and invalidation, hash-table buckets, node stability,
// SSO, deque, PMR arenas, heterogeneous lookup.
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

#include "lab.hpp"

static int g_news = 0;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
#pragma GCC diagnostic pop

// ---- a mini vector -----------------------------------------------------------------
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
