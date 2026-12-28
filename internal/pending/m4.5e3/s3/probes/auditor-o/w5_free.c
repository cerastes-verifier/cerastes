#include <cerastes.h>
#include <stdbool.h>
struct P { int x; int y; };
CERASTES_PURE bool old_ge(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) >= 0;
}
// wrong claim: nothing says y >= 0 at entry
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) { p[j].y = 1; j = j + 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(old_ge, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
