// expect: error check @ L20
// mode: c++20
// twin: tests/memory/fnptr_static_unnamed.cpp
// Pins: record 0076 item 8: an `extern "C"` owner has no internal linkage and is escaped
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

extern "C" int cb(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static int n = 0;
  n = x;
  f(x);
  CERASTES_CHECK(n == x);  // <- here
  return n;
}
