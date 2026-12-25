// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_array_cast_away.c
// Pins: a write through `(int *)K` of a `static const` array
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(void)
{
  int *p = (int *)K;
  p[0] = 5;  // <- here
  return p[0];
}
