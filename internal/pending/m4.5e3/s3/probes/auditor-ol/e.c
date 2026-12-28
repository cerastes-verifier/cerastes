#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool kept(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}
void loc(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct P a[2] = {{1, 2}, {3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[0].y = 5;
    p[i].x = 0;
    i = i + 1;
  }
}
