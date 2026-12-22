// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1 and 12: a typedef written twice with the same list (other parameter and result names) is one contract type, and its contract is still there
#include <cerastes.h>
#include <stddef.h>

typedef int twice_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= x);

typedef int twice_fn(int y)
    CERASTES_REQUIRES(y >= 0)
    CERASTES_ENSURES(s, s >= y);

int keep_arg(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int apply(twice_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r >= 4)
{
  return p(4);
}

int use(void)
{
  return apply(keep_arg);
}
