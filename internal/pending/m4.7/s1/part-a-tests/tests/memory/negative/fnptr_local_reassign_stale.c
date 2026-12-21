// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_local_reassign.c
// Pins: record 0076 item 2: the value of the first assignment is gone after the second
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

int walk(int x)
{
  int (*p)(int) = inc;
  int a = p(x);
  p = dec;
  CERASTES_CHECK(p == inc);  // <- here
  return p(a);
}
