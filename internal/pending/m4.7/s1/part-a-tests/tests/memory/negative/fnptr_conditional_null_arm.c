// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_conditional.c
// Pins: record 0076 item 2, 6: one arm of `?:` is the null constant
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int choose(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : NULL;
  return p(x);  // <- here
}
