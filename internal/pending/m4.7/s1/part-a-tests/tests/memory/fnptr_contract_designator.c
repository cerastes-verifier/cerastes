// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4, 6: a designator as an operand of `==` in `requires` and `ensures`; `f == inc || f == dec` gives the call its `fp != NULL`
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

int either(int (*f)(int), int x)
    CERASTES_REQUIRES(f == inc || f == dec)
{
  return f(x);
}

int is_inc(int (*f)(int))
    CERASTES_ENSURES(r, r == (f == inc))
{
  return f == inc;
}

int use(int x)
{
  int a = either(inc, x);
  int b = either(dec, a);
  return is_inc(inc) == 1 && b != 0;
}
