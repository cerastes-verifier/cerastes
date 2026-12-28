// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 7 (F3): a named global array that is not const as the argument of cerastes_forall in the requires and the ensures of an ordinary function: framed by owns(g) and reads(g), one family of its own beside a formal's, cerastes_old under the binder, the tie of g[0] to the family and the keep fact of reads(g) (`divided`); `quantified` is F-2's row of global_array_reject_expressions.c, now a positive; `second_nonnull` takes the pointer's own value in the quantifier's function (`a != nullptr`)
// Pre-registered from record 0082 item 7 (F3), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool div_ok(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || 100 / a[i] >= 0;
}

CERASTES_PURE bool kept(int i, const int *a, int n, int j)
{
  return !(0 <= i && i < n && i != j) || a[i] == cerastes_old(a[i]);
}

int g[4];

void quantified(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(nonneg, g, 4))
{
}

void fill(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4))
{
  g[0] = 1;
  g[1] = 2;
  g[2] = 3;
  g[3] = 4;
}

int second(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{
  return g[1];
}

void set_one(int j, int v)
    CERASTES_REQUIRES(cerastes_owns(g) && 0 <= j && j < 4)
    CERASTES_ENSURES(cerastes_owns(g) && g[j] == v && cerastes_forall(kept, g, 4, j))
{
  g[j] = v;
}

int divided(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_REQUIRES(100 / g[0] >= 0)
    CERASTES_ENSURES(r, cerastes_reads(g) && cerastes_forall(div_ok, g, 4) && r == 1)
{
  return 1;
}

int beside(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_reads(g))
    CERASTES_REQUIRES(cerastes_forall(pos_at, p, 2) && cerastes_forall(pos_at, g, 2))
    CERASTES_REQUIRES(100 / p[0] >= 0 && 100 / g[0] >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && cerastes_reads(g) && r > 0)
{
  (void)p;
  return g[1];
}

int use(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 9)
{
  fill();
  int v = second();
  CERASTES_CHECK(v > 0);
  (void)v;
  set_one(1, 9);
  CERASTES_CHECK(g[0] > 0);
  return g[1];
}


CERASTES_PURE bool nonnull_pos(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || (a != nullptr && a[i] > 0);
}

int second_nonnull(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonnull_pos, g, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{
  return g[1];
}
