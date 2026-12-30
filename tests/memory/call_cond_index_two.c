// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (b): two arguments of one call chosen by conditionals
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct W
{
  int n;
  int m[2][2];
};


static void gw2(struct W *a, struct W *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b) && a->n == 1 && b->n == 2)
{
  a->n = 1;
  b->n = 2;
}

void pass(int c)
{
  struct W v[2] = {};
  gw2(&v[c ? 1 : 0], &v[c ? 0 : 1]);
  CERASTES_CHECK(v[c ? 1 : 0].n == 1 && v[c ? 0 : 1].n == 2);
}
