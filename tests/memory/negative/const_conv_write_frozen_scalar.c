// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into a frozen scalar
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  const int k = 1;
  int *p = (int *)&k;
  *p = 2;  // <- here
}
