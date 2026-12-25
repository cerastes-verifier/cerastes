// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into the FIRST element of a frozen array
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  const int a[3] = {1, 2, 3};
  ((int *)a)[0] = 5;  // <- here
  return a[1];
}
