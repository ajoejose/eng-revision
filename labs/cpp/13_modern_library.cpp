// Lab for 06-cpp/13-modern-library.md
// optional, variant/visit, string_view, span, mdspan (or a stand-in), ranges, format, <bit>.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <format>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#if __has_include(<mdspan>)
#include <mdspan>
#endif
#if __has_include(<stdfloat>)
#include <stdfloat>
#endif

#include "lab.hpp"

// ---- variant + visit with the "overloaded" helper --------------------------------
template <class... Fs> struct overloaded : Fs... { using Fs::operator()...; };
struct Conv { int k; };
struct MatMul { int m, n, k; };
struct Relu {};
using Op = std::variant<Conv, MatMul, Relu>;
long flops(const Op& op) {
  return std::visit(overloaded{
      [](const Conv& c) { return 2L * c.k * c.k; },
      [](const MatMul& mm) { return 2L * mm.m * mm.n * mm.k; },
      [](const Relu&) { return 0L; }}, op);
}

// ---- span: one function for arrays, vectors and sub-ranges -----------------------
float sum(std::span<const float> xs) { float s = 0; for (float x : xs) s += x; return s; }
void scale4(std::span<float, 4> v, float a) { for (float& x : v) x *= a; }   // static extent

// ---- a 2-D row-major view; std::mdspan where the library has it ---------------------
template <class T>
struct View2D {
  T* p; std::size_t rows, cols;
  T& operator[](std::size_t r, std::size_t c) const { return p[r * cols + c]; }   // C++23 multi-arg []
};

// ---- bf16 by hand with bit_cast ---------------------------------------------------
std::uint16_t to_bf16(float f) {                       // round to nearest even (no NaN handling)
  std::uint32_t u = std::bit_cast<std::uint32_t>(f);
  u += 0x7FFF + ((u >> 16) & 1);
  return static_cast<std::uint16_t>(u >> 16);
}
float from_bf16(std::uint16_t h) { return std::bit_cast<float>(static_cast<std::uint32_t>(h) << 16); }

std::optional<int> find_tile(const std::vector<int>& ids, int want) {
  auto it = std::ranges::find(ids, want);
  if (it == ids.end()) return std::nullopt;
  return static_cast<int>(it - ids.begin());
}

int main() {
  lab::section("optional");
  std::vector<int> ids{7, 3, 9};
  CHECK(find_tile(ids, 9) == 2);
  CHECK(!find_tile(ids, 4).has_value());
  CHECK(find_tile(ids, 3).transform([](int i) { return i * 10; }).value_or(-1) == 10);
  CHECK(find_tile(ids, 4).or_else([] { return std::optional<int>(0); }) == 0);

  lab::section("variant and visit");
  std::vector<Op> graph{MatMul{64, 64, 64}, Relu{}, Conv{3}};
  long total = 0;
  for (const auto& op : graph) total += flops(op);
  CHECK(total == 2L * 64 * 64 * 64 + 18);
  CHECK(std::holds_alternative<Relu>(graph[1]) && std::get_if<Conv>(&graph[0]) == nullptr);
  try { (void)std::get<Conv>(graph[0]); CHECK(false); } catch (const std::bad_variant_access&) { CHECK(true); }
  CHECK(sizeof(Op) <= sizeof(MatMul) + sizeof(std::size_t));   // inline storage + index, no heap

  lab::section("string_view");
  std::string_view line = "matmul:64x64x64";
  auto colon = line.find(':');
  CHECK(line.substr(0, colon) == "matmul" && line.substr(colon + 1).starts_with("64x"));

  lab::section("span");
  std::vector<float> v{1, 2, 3, 4, 5, 6};
  float arr[3] = {1, 1, 1};
  CHECK(sum(v) == 21 && sum(arr) == 3 && sum(std::span(v).subspan(4)) == 11);
  std::array<float, 4> a4{1, 2, 3, 4};
  scale4(a4, 2);
  CHECK(a4[3] == 8);
  CHECK(sizeof(std::span<float>) == 2 * sizeof(void*) && sizeof(std::span<float, 4>) == sizeof(void*));

  lab::section("2-D views (mdspan)");
  std::vector<float> buf(3 * 4);
  for (std::size_t i = 0; i < buf.size(); ++i) buf[i] = static_cast<float>(i);
  View2D<float> A{buf.data(), 3, 4};
  CHECK((A[1, 2] == 6.0f));
#if defined(__cpp_lib_mdspan)
  std::mdspan M(buf.data(), 3, 4);
  CHECK((M[2, 3] == 11.0f) && M.extent(0) == 3);
  std::printf("  std::mdspan available\n");
#else
  std::printf("  std::mdspan not in this standard library (needs a newer libstdc++ or libc++): using View2D\n");
#endif

  lab::section("ranges: lazy pipelines");
  auto evens_squared = std::views::iota(1, 100)
                     | std::views::filter([](int x) { return x % 2 == 0; })
                     | std::views::transform([](int x) { return x * x; })
                     | std::views::take(4);
  std::vector<int> got;
  for (int x : evens_squared) got.push_back(x);
  CHECK((got == std::vector<int>{4, 16, 36, 64}));
  std::vector<std::string> names{"a", "b", "c"};
  std::vector<int> sizes{10, 20, 30};
  int zipped = 0;
  for (auto [n, s] : std::views::zip(names, sizes)) zipped += s * (n == "b");   // C++23
  CHECK(zipped == 20);
  std::vector<int> unsorted{5, 1, 4};
  std::ranges::sort(unsorted);
  CHECK(std::ranges::is_sorted(unsorted));
  struct Kernel { std::string name; double ms; };
  std::vector<Kernel> ks{{"gemm", 2.5}, {"softmax", 0.3}, {"conv", 1.1}};
  std::ranges::sort(ks, {}, &Kernel::ms);                       // projection: sort by member
  CHECK(ks.front().name == "softmax");
  int chunks = 0;
  for (auto c : std::views::iota(0, 10) | std::views::chunk(4)) { (void)c; ++chunks; }  // C++23
  CHECK(chunks == 3);

  lab::section("std::format");
  CHECK(std::format("{:>8.3f}|", 3.14159) == "   3.142|");
  CHECK(std::format("{:#06x} {:b}", 255, 5) == "0x00ff 101");
  CHECK(std::format("{1}-{0}", "a", "b") == "b-a");

  lab::section("<bit>");
  CHECK(std::popcount(0xF0u) == 4 && std::countl_zero(1u) == 31 && std::countr_zero(8u) == 3);
  CHECK(std::bit_width(1000u) == 10 && std::has_single_bit(64u) && std::bit_ceil(100u) == 128u);
  CHECK(std::rotl(0x80000001u, 1) == 0x3u && std::byteswap(0x11223344u) == 0x44332211u);
  CHECK(std::bit_cast<std::uint32_t>(1.0f) == 0x3F800000u);
  CHECK(to_bf16(1.0f) == 0x3F80 && from_bf16(to_bf16(3.140625f)) == 3.140625f);
  CHECK(from_bf16(to_bf16(1.00390625f)) == 1.0f);   // tie rounds to even
  CHECK(std::endian::native == std::endian::little);

  lab::section("<stdfloat> (C++23)");
#if defined(__STDCPP_BFLOAT16_T__)
  std::bfloat16_t b = 1.0bf16;
  b = b + std::bfloat16_t(0.5f);
  CHECK(sizeof(b) == 2 && static_cast<float>(b) == 1.5f);
  CHECK(static_cast<float>(std::bfloat16_t(1.00390625f)) == 1.0f);   // same rounding as to_bf16
#else
  std::printf("  std::bfloat16_t not provided by this compiler\n");
#endif

  return lab::finish();
}
