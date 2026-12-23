// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_equal_designator.c
// Pins: record 0076 item 2: a converted function is never the null pointer
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int identity_of(void)
{
  int (*p)(int) = inc;
  CERASTES_CHECK(p == NULL);  // <- here
  return p(0);
}
