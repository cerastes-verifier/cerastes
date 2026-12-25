// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through a conditional address, one arm of which is an element of a frozen array and the other a mutable local
// Pre-registered from record 0078 items 2, 3 and 13 and Audit LL2 (should-fix 4), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int c)
{
  const int a[2] = {1, 2};
  int o = 0;
  *(c ? (int *)&a[1] : &o) = 9;  // <- here
  return a[0] + o;
}
