#include <cerastes.h>
struct P { static int s; int x; };
CERASTES_PURE bool kept(int k, const P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == cerastes_old(p[k].s);
}
void bad(P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; ++i; }
}
