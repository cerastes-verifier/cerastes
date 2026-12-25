// expect: error invalid-free @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: `free` of the address of a frozen local: the token row speaks first, so `invalid-free`, with "but `k` is a `const` object" (item 13)
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void f(void)
{
  const int k = 1;
  free((void *)&k);  // <- here
}
