// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a caller through the type that owns no `static` local carries the atoms of the escaped functions, and so does its caller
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
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int use(int x)
{
  return other(inc, x);
}
