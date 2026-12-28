#include <cerastes.h>
#include <stddef.h>
struct Q { bool used; int x; };
CERASTES_PURE bool g(int k, const struct Q *p, int m)
{
  return !(0 <= k && k < m) || (!p[k].used && (!cerastes_old(p[k].used) || cerastes_old(p[k].x) == cerastes_old(p[k].x)));
}
void h(CERASTES_MUST_INIT struct Q *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 1 && p[0].used)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0].used = false;
  p[0].x = 3;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(g, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
