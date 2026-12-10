// Tiny helpers shared by the C++ labs: section headers and checks that
// report and count failures instead of aborting at the first one.
#pragma once
#include <cstdio>
#include <cstdlib>

namespace lab {
inline int failures = 0;
inline void section(const char* title) { std::printf("\n== %s ==\n", title); }
inline void check(bool ok, const char* what, const char* file, int line) {
  std::printf("  [%s] %s\n", ok ? "ok" : "FAIL", what);
  if (!ok) { ++failures; std::printf("        at %s:%d\n", file, line); }
}
inline int finish() {
  std::printf("\n%s (%d failure%s)\n", failures ? "FAILED" : "PASSED", failures, failures == 1 ? "" : "s");
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
}  // namespace lab

#define CHECK(...) ::lab::check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __FILE__, __LINE__)
