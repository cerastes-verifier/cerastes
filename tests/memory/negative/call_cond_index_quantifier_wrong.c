// expect: error check @ L43
// mode: c23, c++20
// twin: tests/memory/call_cond_index_quantifier.c
// Pins: record 0086 item 10 (b): the wrong twin of the quantified base
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool is0(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == 0;
}

static int h1(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int h2(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int gq(int *a, int x)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2) && cerastes_forall(is0, a, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 2) && r == x);

static int gr(int *p, int x)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0] == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == x && p[0] == 0)
{
  (void)p[0];
  return x;
}

int pass(void)
{
  int a[4] = {0};
  int b[4] = {0};
  int r = gq(&a[1], h1()) + gr(&b[0], (h2(), 1));
  CERASTES_CHECK(r == 3);
  return r;
}
