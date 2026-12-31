// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (b): a sibling call stands between the binding of a value that reads variables alone and its call, which still passes the local
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct W
{
  int n;
  int m[2][2];
};

static int gi(struct W *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(r, cerastes_owns(*w) && w->n == 1 && r == 1)
{
  w->n = 1;
  return 1;
}

static int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int pass(int c)
{
  struct W v[2] = {};
  int r = one() + gi(&v[c ? 1 : 0]);
  CERASTES_CHECK(r == 2 && v[c ? 1 : 0].n == 1);
  return r;
}
