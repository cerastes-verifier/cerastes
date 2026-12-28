#include <cerastes.h>
#include <stddef.h>
struct Q { int used; int x; };
CERASTES_PURE bool on(int k, const struct Q *p, int m)
{
  return !(0 <= k && k < m) || p[k].used == 1;
}
CERASTES_PURE bool g(int k, const struct Q *p, int m)
{
  return !(0 <= k && k < m) || (p[k].used == 0 && (cerastes_old(p[k].used) != 1 || p[k].x == p[k].x));
}
void h(struct Q *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 1 && cerastes_forall(on, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct Q t;
  t.used = 0;
  p[0] = t;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(g, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  p[0].x = 1;
}
