// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 question 744: a pointer typedef declared twice, the contract type first: the contract is the one read
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0);
typedef first_fn *FP;
typedef int (*FP)(int x);

static int same(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0)
{
  return x;
}

static int f(FP p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r > 0)
{
  return p(5);
}

int use(void)
{
  int r = f(same);
  CERASTES_CHECK(r > 0);
  return r;
}
