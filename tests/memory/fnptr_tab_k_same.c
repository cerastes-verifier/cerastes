// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R3: elements of one K are read, stored and copied
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int low_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

int use(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r >= 0)
{
  low_fn *o = one;
  low_fn *t[2] = {one, o};
  t[1] = t[0];
  low_fn *s = t[1];
  return t[i](0) + 0 * s(0);
}
