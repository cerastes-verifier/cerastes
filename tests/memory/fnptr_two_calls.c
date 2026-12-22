// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6: two calls through pointers of one type in one expression
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int compare(int (*f)(int), int (*g)(int), int x)
    CERASTES_REQUIRES(f != NULL && g != NULL)
{
  return f(x) < g(x);
}

int use(int x)
{
  return compare(inc, dec, x);
}
