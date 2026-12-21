// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1, 5: implementers of two types in one unit
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

long same(long x)
{
  return x;
}

long use(int x)
{
  int (*p)(int) = inc;
  long (*q)(long) = same;
  int a = p(x);
  return q(a);
}
