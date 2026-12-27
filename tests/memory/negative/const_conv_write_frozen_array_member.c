// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(int *)` into an element of an array member of a frozen structure
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

struct R {
  int a[3];
  int n;
};

void f(void)
{
  const struct R s = {{1, 2, 3}, 4};
  *(int *)&s.a[1] = 5;  // <- here
}
