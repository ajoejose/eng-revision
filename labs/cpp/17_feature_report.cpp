// Lab for 06-cpp/17-standards-cpp11-to-cpp26.md
// Which C++ features does this compiler + standard library actually provide?
// Feature-test macros (C++20 <version>) answer that without guessing from version numbers.
#include <cstdio>
#include <version>

#include "lab.hpp"

struct Feature { const char* name; long value; const char* standard; };

#define F(macro, std) Feature{#macro, macro, std}
#define MISSING(macro, std) Feature{#macro, 0, std}

int main() {
  std::printf("__cplusplus = %ldL\n", static_cast<long>(__cplusplus));
#if defined(__clang__)
  std::printf("compiler: clang %d.%d", __clang_major__, __clang_minor__);
#elif defined(__GNUC__)
  std::printf("compiler: gcc %d.%d", __GNUC__, __GNUC_MINOR__);
#endif
#if defined(_GLIBCXX_RELEASE)
  std::printf(", libstdc++ %d\n", _GLIBCXX_RELEASE);
#elif defined(_LIBCPP_VERSION)
  std::printf(", libc++ %d\n", _LIBCPP_VERSION);
#else
  std::printf("\n");
#endif

  const Feature features[] = {
    // language
#ifdef __cpp_concepts
      F(__cpp_concepts, "C++20"),
#else
      MISSING(__cpp_concepts, "C++20"),
#endif
#ifdef __cpp_impl_coroutine
      F(__cpp_impl_coroutine, "C++20"),
#else
      MISSING(__cpp_impl_coroutine, "C++20"),
#endif
#ifdef __cpp_explicit_this_parameter
      F(__cpp_explicit_this_parameter, "C++23"),
#else
      MISSING(__cpp_explicit_this_parameter, "C++23"),
#endif
#ifdef __cpp_multidimensional_subscript
      F(__cpp_multidimensional_subscript, "C++23"),
#else
      MISSING(__cpp_multidimensional_subscript, "C++23"),
#endif
#ifdef __cpp_if_consteval
      F(__cpp_if_consteval, "C++23"),
#else
      MISSING(__cpp_if_consteval, "C++23"),
#endif
#ifdef __cpp_pack_indexing
      F(__cpp_pack_indexing, "C++26"),
#else
      MISSING(__cpp_pack_indexing, "C++26"),
#endif
    // library
#ifdef __cpp_lib_ranges
      F(__cpp_lib_ranges, "C++20"),
#else
      MISSING(__cpp_lib_ranges, "C++20"),
#endif
#ifdef __cpp_lib_format
      F(__cpp_lib_format, "C++20"),
#else
      MISSING(__cpp_lib_format, "C++20"),
#endif
#ifdef __cpp_lib_jthread
      F(__cpp_lib_jthread, "C++20"),
#else
      MISSING(__cpp_lib_jthread, "C++20"),
#endif
#ifdef __cpp_lib_expected
      F(__cpp_lib_expected, "C++23"),
#else
      MISSING(__cpp_lib_expected, "C++23"),
#endif
#ifdef __cpp_lib_mdspan
      F(__cpp_lib_mdspan, "C++23"),
#else
      MISSING(__cpp_lib_mdspan, "C++23"),
#endif
#ifdef __cpp_lib_print
      F(__cpp_lib_print, "C++23"),
#else
      MISSING(__cpp_lib_print, "C++23"),
#endif
#ifdef __cpp_lib_generator
      F(__cpp_lib_generator, "C++23"),
#else
      MISSING(__cpp_lib_generator, "C++23"),
#endif
#ifdef __cpp_lib_flat_map
      F(__cpp_lib_flat_map, "C++23"),
#else
      MISSING(__cpp_lib_flat_map, "C++23"),
#endif
#ifdef __cpp_lib_move_only_function
      F(__cpp_lib_move_only_function, "C++23"),
#else
      MISSING(__cpp_lib_move_only_function, "C++23"),
#endif
#ifdef __cpp_lib_ranges_to_container
      F(__cpp_lib_ranges_to_container, "C++23"),
#else
      MISSING(__cpp_lib_ranges_to_container, "C++23"),
#endif
#ifdef __cpp_lib_saturation_arithmetic
      F(__cpp_lib_saturation_arithmetic, "C++26"),
#else
      MISSING(__cpp_lib_saturation_arithmetic, "C++26"),
#endif
#ifdef __cpp_lib_inplace_vector
      F(__cpp_lib_inplace_vector, "C++26"),
#else
      MISSING(__cpp_lib_inplace_vector, "C++26"),
#endif
  };

  lab::section("feature-test macros");
  int have = 0;
  for (const auto& f : features) {
    std::printf("  %-34s %-6s %s\n", f.name, f.standard, f.value ? "yes" : "--");
    have += f.value != 0;
  }
  std::printf("  %d of %zu checked features available\n", have, sizeof(features) / sizeof(features[0]));
  CHECK(have > 0);
#ifdef __cpp_concepts
  CHECK(__cpp_concepts >= 201907L);  // the labs need C++20 concepts
#endif
  return lab::finish();
}
