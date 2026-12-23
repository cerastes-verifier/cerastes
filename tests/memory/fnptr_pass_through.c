// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 3, 6: a pointer parameter and a pointer local passed on to another function
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int apply2(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  int a = apply(f, x);
  return apply(f, a);
}

int use(int x)
{
  int (*p)(int) = inc;
  return apply2(p, x);
}
