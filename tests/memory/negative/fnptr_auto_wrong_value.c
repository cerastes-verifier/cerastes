// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_auto.c
// Pins: record 0076 item 4: an `auto` local holds the number of its own designator, not of another function of the signature
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int use(void)
{
  auto d = inc;
  CERASTES_CHECK(d == dec);  // <- here
  return d(1) > 0;
}
