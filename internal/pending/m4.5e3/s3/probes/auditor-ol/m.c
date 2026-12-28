#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool xy(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].x) <= cerastes_old(p[k].y);
}
CERASTES_PURE bool yx(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].y == 1 && cerastes_old(p[k].y) >= cerastes_old(p[k].x));
}
void two(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(xy, p, n) && cerastes_forall(yx, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 1;
    i = i + 1;
  }
}
