// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_run_internal.c
// Pins: record 0076 item 8: the same through a function without a body that takes a pointer: the exported owner's `static` local is unknown after it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void run(int (*cb)(int))
    CERASTES_ENSURES(true);

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int g(int x)
{
  static int n = 0;
  n = x;
  run(inc);
  CERASTES_CHECK(n == x);  // <- here
  return n;
}
