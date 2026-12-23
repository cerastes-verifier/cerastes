// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1, 3: `typedef first_fn same_fn` is the same contract type: assignment, `==`, `!=` and `?:` between the two, and a function's name converts to either
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= 0);

typedef first_fn same_fn;

int keep_arg(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int zero(int x)
    CERASTES_ENSURES(r, r == 0)
{
  (void)x;
  return 0;
}

int pick(int c, first_fn *a, same_fn *b)
    CERASTES_REQUIRES(a != NULL && b != NULL)
    CERASTES_ENSURES(r, r >= 0)
{
  first_fn *p = a;
  p = b;
  if (a == b) {
    return a(0);
  }
  first_fn *q = c != 0 ? a : b;
  if (p != q) {
    return p(2);
  }
  return q(1);
}

int use(int c)
{
  return pick(c, keep_arg, zero) > pick(c, zero, keep_arg);
}
