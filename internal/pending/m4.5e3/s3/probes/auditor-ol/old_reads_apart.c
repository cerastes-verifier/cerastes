#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 0;
}

CERASTES_PURE bool both_zero(int k, const struct P *p, int lo, int hi)
{
  return !(0 <= k) || ((!(k < lo) || p[k].y == 0) && (!(k < hi) || cerastes_old(p[k].y) == 0));
}

CERASTES_PURE bool old_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) == 0;
}

CERASTES_PURE bool still_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].y >= 0 && p[k].y == 0 && cerastes_old(p[k].y) >= 0);
}

CERASTES_PURE bool not_above(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y <= cerastes_old(p[k].y);
}

void one_clause(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 100 && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  n = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && cerastes_forall(both_zero, p, n - 1, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n - 1) {
    p[i].x = 0;
    i = i + 1;
  }
}

void two_clauses(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 100 && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  n = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && cerastes_forall(old_zero, p, n - 1) && cerastes_forall(old_zero, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n - 1) {
    p[i].x = 0;
    i = i + 1;
  }
}

void old_added(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(still_zero, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 1;
    i = i + 1;
  }
}

void states_exchanged(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(not_above, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 1;
    i = i + 1;
  }
}
