// UB demo: dereferencing first tells the compiler the pointer can't be null.
#include <cstdio>
__attribute__((noinline)) int read_then_check(int* p, bool* checked) {
  int v = *p;                 // UB if p is null...
  if (p == nullptr) { *checked = true; return -1; }  // ...so this check may be deleted
  return v;
}
int main(int argc, char**) {
  int x = 42;
  bool checked = false;
  int* p = argc > 5 ? nullptr : &x;   // never null here; look at the assembly instead
  std::printf("%d (null check kept: inspect with objdump -d)\n", read_then_check(p, &checked));
}
