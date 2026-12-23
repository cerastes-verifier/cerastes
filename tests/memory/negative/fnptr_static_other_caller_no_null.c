// expect: error null-dereference @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_static_other_caller.c
// Pins: record 0076 item 6, 8: in a unit with an escaped `static` local the call keeps its `fp != NULL` row
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int cb(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static int n = 0;
  n = x;
  return f(n);
}

int other(int (*f)(int), int x)
{
  return f(x);  // <- here
}

int use(int x)
{
  return other(inc, x);
}
