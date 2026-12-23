// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6: `f(f(x))`, a call through a pointer as an argument of a direct call, and one whose result is discarded
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int twice(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(f(x));
}

int argument(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return inc(f(x));
}

int discarded(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  f(x);
  return x;
}

int use(int x)
{
  int a = twice(inc, x);
  a = argument(inc, a);
  return discarded(inc, a);
}
