// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6: the three spellings of a call through a pointer: `f(x)`, `(*f)(x)`, `(f)(x)`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int plain(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return (f)(x);
}

int starred(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return (*f)(x);
}

int use(int x)
{
  int a = plain(inc, x);
  return starred(inc, a);
}
