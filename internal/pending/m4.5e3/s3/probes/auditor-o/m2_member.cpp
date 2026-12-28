#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE bool kept_y(int k, const P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}
struct S {
  int z;
  void fill(P *q, P *p, int n)
      CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 0 <= n)
      CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n))
  {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
    CERASTES_DECREASES(n - i)
    while (i < n) { p[i].y = 0; i = i + 1; }
  }
};
