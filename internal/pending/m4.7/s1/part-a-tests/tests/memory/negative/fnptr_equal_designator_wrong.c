// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_designator.c
// Pins: record 0076 item 2, 4: two functions never have one number
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int identity_of(void)
{
  int (*p)(int) = inc;
  CERASTES_CHECK(p == dec);  // <- here
  return p(0);
}
