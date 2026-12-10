// Lab for 06-cpp/09-compile-time-programming.md
// constexpr evolution, consteval, constinit, if consteval, compile-time tables.
#include <array>
#include <cmath>
#include <cstdint>
#include <numeric>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include "lab.hpp"

// C++11 style: one return statement, recursion only.
constexpr int fact11(int n) { return n <= 1 ? 1 : n * fact11(n - 1); }
// C++14 style: loops and locals.
constexpr int fact14(int n) { int r = 1; for (int i = 2; i <= n; ++i) r *= i; return r; }
// Pre-constexpr metaprogramming: the same thing with templates.
template <int N> struct Fact { static constexpr int value = N * Fact<N - 1>::value; };
template <> struct Fact<0> { static constexpr int value = 1; };

// C++20: dynamic allocation inside constant evaluation (freed before it ends).
constexpr int sum_of_squares(int n) {
  std::vector<int> v(n);
  std::iota(v.begin(), v.end(), 1);
  int s = 0;
  for (int x : v) s += x * x;
  return s;
}
constexpr std::size_t count_words(std::string_view text) {
  std::string s;        // constexpr std::string (C++20)
  for (char c : text) s.push_back(c);
  std::size_t words = 0; bool in = false;
  for (char c : s) { bool sp = c == ' '; if (!sp && !in) ++words; in = !sp; }
  return words;
}

// consteval: must run at compile time.
consteval std::uint32_t fnv1a(std::string_view s) {
  std::uint32_t h = 2166136261u;
  for (char c : s) { h ^= static_cast<std::uint8_t>(c); h *= 16777619u; }
  return h;
}

// if consteval (C++23): different code at compile time and run time.
constexpr double my_sqrt(double x) {
  if consteval {
    double r = x;  // Newton iteration: allowed in constant evaluation
    for (int i = 0; i < 40; ++i) r = 0.5 * (r + x / r);
    return r;
  } else {
    return std::sqrt(x);  // fast hardware instruction at run time
  }
}

// A compile-time lookup table: popcount of every byte.
constexpr auto make_popcount_table() {
  std::array<std::uint8_t, 256> t{};
  for (int i = 0; i < 256; ++i) { int c = 0; for (int b = i; b; b >>= 1) c += b & 1; t[i] = static_cast<std::uint8_t>(c); }
  return t;
}
constexpr auto kPopcount = make_popcount_table();

// constinit: static initialisation guaranteed, variable stays mutable.
constinit int g_launches = 0;
constinit const char* g_backend = "npu";

// A kernel config checked at compile time.
template <int TM, int TN, int TK>
struct TileConfig {
  static constexpr int bytes = TM * TK * 2 + TK * TN * 2 + TM * TN * 4;  // bf16 A, B; fp32 C
  static_assert(bytes <= 32 * 1024, "tile set exceeds 32 KB local memory");
  static_assert(TM % 4 == 0 && TN % 4 == 0, "tiles must be multiples of the vector width");
};

int main() {
  lab::section("constexpr at compile time and at run time");
  static_assert(fact11(10) == 3628800 && fact14(10) == 3628800 && Fact<10>::value == 3628800);
  volatile int n = 10;                 // not a constant: the same function runs at run time
  CHECK(fact14(n) == 3628800);

  lab::section("C++20: vector and string in constant evaluation");
  static_assert(sum_of_squares(10) == 385);
  static_assert(count_words("tile the loop then fuse") == 5);
  CHECK(true);

  lab::section("consteval and if consteval");
  constexpr auto h = fnv1a("matmul");  // a compile-time hash: e.g. for switch on op names
  switch (fnv1a("matmul")) { case h: CHECK(true); break; default: CHECK(false); }
  constexpr double ct = my_sqrt(2.0);
  volatile double two = 2.0;
  double rt = my_sqrt(two);
  CHECK(std::abs(ct - rt) < 1e-12);

  lab::section("compile-time lookup table");
  static_assert(kPopcount[0] == 0 && kPopcount[255] == 8 && kPopcount[0b1011] == 3);
  int total = 0;
  for (int i = 0; i < 256; ++i) total += kPopcount[i];
  CHECK(total == 1024);                // 8 bits × 128 average ones

  lab::section("constinit globals are mutable");
  ++g_launches;
  CHECK(g_launches == 1 && std::string(g_backend) == "npu");

  lab::section("tile budgets checked at compile time");
  CHECK(TileConfig<64, 64, 64>::bytes == 32768);
  // TileConfig<64, 64, 128>{};  // uncomment: "tile set exceeds 32 KB local memory"
  CHECK(std::is_constant_evaluated() == false);  // always false in a non-constant context

  return lab::finish();
}
