// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4: a designator as an operand of `==` in a loop invariant; the invariant gives the call its `fp != NULL`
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

int alternate(int n, int x)
    CERASTES_REQUIRES(0 <= n)
{
  int (*p)(int) = inc;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (p == inc || p == dec))
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    x = p(x);
    p = x > 0 ? dec : inc;
  }
  return x;
}
