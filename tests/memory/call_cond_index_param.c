// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (b): an element of a parameter's range chosen by a conditional is lent to a callee, and a matrix member chosen by a condition that reads a member
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct S
{
  int n;
  int m[2];
};

static void gs(struct S *w)
    CERASTES_REQUIRES(cerastes_owns(*w))
    CERASTES_ENSURES(cerastes_owns(*w) && w->n == 1)
{
  w->n = 1;
}

void param(struct S *v, int c)
    CERASTES_REQUIRES(cerastes_owns_range(v, 2))
    CERASTES_ENSURES(cerastes_owns_range(v, 2))
{
  gs(&v[c ? 1 : 0]);
  CERASTES_CHECK(v[c ? 1 : 0].n == 1);
}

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

struct H
{
  int i;
};

void member(struct H *h)
    CERASTES_REQUIRES(cerastes_reads(h->i))
    CERASTES_ENSURES(cerastes_reads(h->i))
{
  struct W v[2] = {};
  gw(&v[h->i ? 1 : 0]);
  CERASTES_CHECK(v[h->i ? 1 : 0].n == 1);
}
