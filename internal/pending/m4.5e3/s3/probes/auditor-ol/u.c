#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; bool used; };
void release(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n));
CERASTES_PURE bool f(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (cerastes_old(p[k].y) >= 0 && (!cerastes_old(p[k].used) || p[k].used || cerastes_old(p[k].x) == p[k].x));
}
void g(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 0)
{
  release(p, n);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(f, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
