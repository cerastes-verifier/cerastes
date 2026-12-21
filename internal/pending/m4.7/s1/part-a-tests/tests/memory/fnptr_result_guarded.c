// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6: the result of a call through a pointer, tested before arithmetic on it
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int next(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  int r = f(x);
  return r < INT_MAX ? r + 1 : r;
}

int use(int x)
{
  return next(inc, x);
}
