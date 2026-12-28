// expect: error precondition @ L12
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/stdlib_abs_libstdcxx.cpp
// Pins: the `requires` of vlibc's abs is read through <stdlib.h> under libstdc++: an argument that may be the most negative int fails it
// Pre-registered from record 0083 "Tests" item 4, before any run of this file: precondition at the call
#include <stdlib.h>
#include <cerastes.h>

int magnitude(int v)
{
  return abs(v);  // <- here
}
