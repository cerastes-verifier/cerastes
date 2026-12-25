// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into a member of a frozen structure
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

void f(void)
{
  const struct S s = {1, 2};
  *(int *)&s.x = 5;  // <- here
}
