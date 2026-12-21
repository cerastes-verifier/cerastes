// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 3, 4, 6: a call through a pointer parameter under `f != NULL`, and a designator passed as an argument (one implementer)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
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

int use(int x)
{
  return apply(inc, x);
}
