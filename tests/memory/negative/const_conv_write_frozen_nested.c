// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into a nested member of a frozen structure
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct Q {
  struct P p;
  int n;
};

void f(void)
{
  const struct Q q = {{3, 4}, 5};
  *(int *)&q.p.y = 5;  // <- here
}
