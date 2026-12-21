// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2: a pointer local assigned a designator, another one and the null constant
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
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

int walk(int x)
{
  int (*p)(int) = inc;
  int a = p(x);
  p = dec;
  CERASTES_CHECK(p == dec);
  int b = p(a);
  p = NULL;
  CERASTES_CHECK(p == NULL);
  return p == NULL ? b : p(b);
}
