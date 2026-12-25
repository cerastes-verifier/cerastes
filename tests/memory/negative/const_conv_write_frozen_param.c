// expect: error permission @ L11
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into the copy of a `const` parameter
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

void f(const int x)
{
  *(int *)&x = 5;  // <- here
}
