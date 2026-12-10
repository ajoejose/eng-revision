#!/bin/bash
# Build each UB demo with different flags and show how the output changes.
# These programs are deliberately wrong; they're not part of ctest.
cd "$(dirname "$0")"
CXX=${CXX:-g++}
demo() {  # demo FILE FLAGS...
  local f=$1; shift
  echo "=== $f ($CXX)"
  for flags in "$@"; do
    $CXX -std=c++20 -w $flags $f.cpp -o /tmp/ub_$f 2>/dev/null && printf "  %-28s " "$flags" && /tmp/ub_$f 2>&1 | head -1
  done
}
demo signed_overflow "-O0" "-O2" "-O2 -fwrapv" "-O2 -fsanitize=undefined"
demo strict_aliasing "-O0" "-O2" "-O2 -fno-strict-aliasing"
demo uninitialised   "-O0" "-O2"
# GCC 13 still folds the read even with auto-var-init; Clang honours it.
command -v clang++ >/dev/null && CXX=clang++ demo uninitialised "-O2" "-O2 -ftrivial-auto-var-init=zero" "-O2 -ftrivial-auto-var-init=pattern"
echo "=== null_check: read_then_check at -O2 (the null branch is gone)"
$CXX -std=c++20 -O2 -c null_check.cpp -o /tmp/ub_null.o && objdump -d --no-show-raw-insn -C /tmp/ub_null.o | sed -n '/<read_then_check/,/^$/p'
