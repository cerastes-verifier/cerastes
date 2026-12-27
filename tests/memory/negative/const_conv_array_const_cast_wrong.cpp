// expect: error permission @ L12
// mode: c++20
// twin: tests/memory/const_conv_array_const_cast.cpp
// Pins: a write through `const_cast<int *>(K)` of a `static const` array
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f()
{
  int *p = const_cast<int *>(K);
  p[0] = 5;  // <- here
  return p[0];
}
