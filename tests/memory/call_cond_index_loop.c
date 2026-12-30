// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (b): a lend chosen by a conditional in a loop body
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct W
{
  int n;
  int m[2][2];
};

static void gw(struct W *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(cerastes_owns(*w) && w->n == 1)
{
  w->n = 1;
}

void pass(int c)
{
  struct W v[2] = {};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    gw(&v[c ? 1 : 0]);
    i = i + 1;
  }
}
