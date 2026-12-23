// expect: error null-dereference @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_conditional.c
// Pins: record 0076 item 2, 6: one arm of `?:` is the null constant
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
