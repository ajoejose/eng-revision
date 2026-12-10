// Lab for 06-cpp/14-undefined-behaviour-and-performance.md
// The defined alternatives to common UB. (The UB itself is in labs/cpp/ub/, run by ub/run.sh.)
#include <bit>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <new>
#include <numeric>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "lab.hpp"

// ---- type punning: memcpy, bit_cast, char access -----------------------------------
std::uint32_t bits_memcpy(float f) { std::uint32_t u; std::memcpy(&u, &f, sizeof u); return u; }
std::uint32_t bits_bitcast(float f) { return std::bit_cast<std::uint32_t>(f); }

// Load an int32 from any byte address (alignment- and aliasing-safe; compiles to one mov on x86).
std::int32_t load_i32(const std::byte* p) { std::int32_t v; std::memcpy(&v, p, sizeof v); return v; }

// ---- checked arithmetic --------------------------------------------------------------
std::optional<int> checked_mul(int a, int b) {
  int r;
  if (__builtin_mul_overflow(a, b, &r)) return std::nullopt;
  return r;
}
int saturating_add(int a, int b) {           // what C++26 std::add_sat does
  int r;
  if (!__builtin_add_overflow(a, b, &r)) return r;
  return b > 0 ? INT_MAX : INT_MIN;
}
std::uint32_t safe_shl(std::uint32_t x, unsigned s) { return s < 32 ? x << s : 0; }  // x << 32 is UB

// ---- object lifetime in raw storage -----------------------------------------------------
struct Desc { const int id; float scale; };
static_assert(std::is_trivially_copyable_v<Desc>);

// ---- aliasing: the compiler must handle overlap unless told otherwise --------------
void add_into(float* dst, const float* src, int n) { for (int i = 0; i < n; ++i) dst[i] += src[i]; }
void add_into_restrict(float* __restrict dst, const float* __restrict src, int n) {
  for (int i = 0; i < n; ++i) dst[i] += src[i];  // promise: no overlap → vectorise without checks
}

// ---- assumptions -------------------------------------------------------------------------
int div_by_tile(int x, int tile) {
#if __has_cpp_attribute(assume)
  [[assume(tile > 0 && (tile & (tile - 1)) == 0)]];  // C++23: tile is a power of two (GCC 13, Clang 19)
#endif
  return x / tile;                                   // may compile to a shift
}
int decode(int kind) {
  switch (kind) {
    case 0: return 10;
    case 1: return 20;
  }
  std::unreachable();                                // C++23: kind is always 0 or 1
}

int main() {
  lab::section("type punning without UB");
  CHECK(bits_memcpy(1.0f) == 0x3F800000u && bits_bitcast(-2.0f) == 0xC0000000u);
  float f = 1.0f;
  const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&f);  // char may alias anything
  CHECK(bytes[3] == 0x3F && bytes[2] == 0x80);  // little-endian
  alignas(4) std::byte buf[8] = {};
  std::int32_t val = 0x12345678;
  std::memcpy(buf + 1, &val, 4);                // deliberately misaligned
  CHECK(load_i32(buf + 1) == 0x12345678);

  lab::section("checked and saturating arithmetic");
  CHECK(checked_mul(46341, 46341) == std::nullopt);    // 46341² > INT_MAX
  CHECK(checked_mul(46340, 46340) == 2147395600);
  CHECK(saturating_add(INT_MAX, 1) == INT_MAX && saturating_add(INT_MIN, -1) == INT_MIN);
  CHECK(std::uint32_t{0} - 1u == UINT32_MAX);          // unsigned wraps: defined
  CHECK(std::midpoint(INT_MAX - 1, INT_MAX) == INT_MAX - 1);   // (a + b) / 2 would overflow
  CHECK(safe_shl(1, 31) == 0x80000000u && safe_shl(1, 32) == 0);
  CHECK((-7) >> 1 == -4);                              // arithmetic shift: defined since C++20

  lab::section("object lifetime in raw storage");
  alignas(Desc) std::byte storage[sizeof(Desc)];
  Desc* d = ::new (storage) Desc{1, 0.5f};             // placement new starts the lifetime
  CHECK(d->id == 1);
  d->~Desc();
  Desc* d2 = ::new (storage) Desc{2, 0.25f};           // a new object with a const member
  CHECK(d2->id == 2);
  CHECK(std::launder(reinterpret_cast<Desc*>(storage))->id == 2);  // old pointers need launder

  lab::section("aliasing: overlap gives a different (correct) answer");
  std::vector<float> a(9);
  std::iota(a.begin(), a.end(), 0.0f);
  add_into(a.data() + 1, a.data(), 8);                 // dst overlaps src shifted by one
  CHECK(a[8] == 36.0f);                                // running prefix sum: 0+1+...+8
  std::vector<float> x(8, 1.0f), y(8, 2.0f);
  add_into_restrict(x.data(), y.data(), 8);            // no overlap: the promise holds
  CHECK(x[7] == 3.0f);

  lab::section("[[assume]] and std::unreachable");
  CHECK(div_by_tile(100, 16) == 6 && decode(1) == 20);

  lab::section("evaluation order (C++17)");
  int i = 1;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsequence-point"
  i = i++ + 1;                                         // defined since C++17 (GCC still warns): i == 2
#pragma GCC diagnostic pop
  CHECK(i == 2);
  std::vector<int> order;
  auto note = [&](int k) { order.push_back(k); return k; };
  (void)(note(1) << note(2));                          // shift operands: left to right since C++17
  CHECK((order == std::vector<int>{1, 2}));

  return lab::finish();
}
