#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_nonneg(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x >= 0;
}
void by_root(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = -1;
    i = i + 1;
  }
}
