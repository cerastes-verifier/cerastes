// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4: every conversion site of Part A with a function that needs nothing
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

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int sites(int c, int x, int (*f)(int))
    CERASTES_REQUIRES(f == inc || f != dec || f == &dec)
    CERASTES_ENSURES(r, r == (f == inc))
{
  int (*p)(int) = &inc;
  int (*q)(int) = (dec);
  p = dec;
  p = c != 0 ? inc : q;
  CERASTES_CHECK(f == inc || f != inc);
  int never = 0;
  if (never != 0) {
    q = inc;
  }
  int a = p(x);
  a = apply(inc, a);
  (void)a;
  return f == inc;
}
