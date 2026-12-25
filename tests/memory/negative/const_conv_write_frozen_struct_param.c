// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into a member of a by-value `const` structure parameter
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

void f(const struct S s)
{
  *(int *)&s.y = 5;  // <- here
}
