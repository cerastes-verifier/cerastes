// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_local.c
// Pins: record 0076 item 9: the initializer's value is not known on entry of a `static` local
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int step(int x)
{
  static int (*p)(int) = inc;
  return p(x);  // <- here
}

int main(void)
{
  return step(1) > 0;
}
