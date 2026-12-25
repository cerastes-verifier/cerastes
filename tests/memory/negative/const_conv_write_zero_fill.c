// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into an element that the initializer left to the zero fill: a freeze that counts only the written elements leaves it writable
// Pre-registered from record 0078 items 2, 3 and 13 and Audit LL2 (should-fix 4), before any run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  const int a[3] = {1};
  ((int *)a)[2] = 9;  // <- here
  return a[0];
}
