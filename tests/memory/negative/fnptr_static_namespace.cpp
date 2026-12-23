// expect: error check @ L21
// mode: c++20
// twin: tests/memory/fnptr_static_unnamed.cpp
// Pins: record 0076 item 8: a `static` owner in a named namespace, reached by an exported function of another, counts for an escaped function
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

namespace a {
static int owner(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static int n = 0;
  n = x;
  f(x);
  CERASTES_CHECK(n == x);  // <- here
  return n;
}

static int helper(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return owner(x, f);
}

int entry(int x)
{
  return helper(x, inc);
}
}
