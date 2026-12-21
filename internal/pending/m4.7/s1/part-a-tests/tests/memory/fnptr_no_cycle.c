// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 7: calls through pointers that close no cycle: a function of one type calls through another, and a measured recursion calls through a pointer whose implementers call nothing
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

long through(long x)
{
  int (*p)(int) = inc;
  int r = p(0);
  return r > 0 ? x : 0L;
}

long use_long(long x)
{
  long (*q)(long) = through;
  return q(x);
}

unsigned rec(int (*f)(int), unsigned n)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  int r = f(1);
  if (r > 0) {
    return rec(f, n - 1U);
  }
  return 0U;
}

unsigned start(unsigned n)
{
  return rec(inc, n);
}
