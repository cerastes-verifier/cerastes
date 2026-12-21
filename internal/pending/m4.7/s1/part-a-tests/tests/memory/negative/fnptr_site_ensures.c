// expect: error function-type @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item 4, 5: the conversion site in an `ensures` is read: the implementer needs `x > 0`
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int use(int (*f)(int))
    CERASTES_ENSURES(r, r == (f == pos) || r != 0)  // <- here
{
  return 1;
}
