// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_static_internal.c
// Pins: record 0076 item 8: an escaped function's whole set counts: the `static` owner is reached through an exported caller
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int cb(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static int n = 0;
  n = x;
  f(x);
  CERASTES_CHECK(n == x);  // <- here
  return n;
}

int outer(int x)
{
  return cb(x, inc);
}
