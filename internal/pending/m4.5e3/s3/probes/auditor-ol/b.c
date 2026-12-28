#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 0;
}
CERASTES_PURE bool one(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].y == 1 && cerastes_old(p[k].y) == 1 && cerastes_old(p[k].y) >= 0);
}
void ones(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(one, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 1;
    i = i + 1;
  }
}
