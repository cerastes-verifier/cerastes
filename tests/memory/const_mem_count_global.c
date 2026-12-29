// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` member as the count of `cerastes_forall` over a global object that no call lends: in `requires`, `ensures`, a loop invariant and a `check`, with the object held whole or in two atoms (record 0078 item 10 and record 0082 item 8)
// From S15's Audit K: the correct forms of its e1w.c and the loop of its e2.c; e2.c's lend of the global waits for a gap of the lint (internal/notes/m4.8.md, lint_gcall.c)
#include <cerastes.h>
#include <stddef.h>

struct s {
  const int n;
  int items[4];
};

CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }

struct s g = {3, {1, 2, 3, -4}};

void wg_1(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g.items[0] = 7;
  CERASTES_CHECK(cerastes_forall(nonneg, g.items, g.n));
}

void wg_2(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
{
  g.items[2] = 1;
}

void wg_4(void)
    CERASTES_REQUIRES(cerastes_reads(g.n) && cerastes_owns(g.items) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_reads(g.n) && cerastes_owns(g.items))
{
  g.items[0] = 1;
}

void wg_5(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g))
{
  CERASTES_CHECK(cerastes_forall(nonneg, g.items, g.n));
}

void loop_g(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, g.items, g.n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g.items[i] = 5;
    i = i + 1;
  }
}
