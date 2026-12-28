#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool both(int k, const struct P *p, int lo, int hi)
{
  return !(0 <= k) || ((!(k < lo) || p[k].y == 0) && (!(k < hi) || cerastes_old(p[k].y) == 0));
}
CERASTES_PURE bool zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 0;
}
void raised(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 100 && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int m = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && m == n + 1 && cerastes_forall(both, p, n, m))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}
