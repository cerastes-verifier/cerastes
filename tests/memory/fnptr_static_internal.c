// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the same owner with internal linkage, not converted and reached by no exported function but `main` (which is not escaped): the call through the pointer keeps the `static` local
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int cb(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static int n = 0;
  n = x;
  f(x);
  CERASTES_CHECK(n == x);
  return n;
}

int main(void)
{
  return cb(1, inc);
}
