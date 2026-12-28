#include <cerastes.h>
#include <stddef.h>
struct T { int a; int b; };
struct I { int a; int b; struct T t; };
CERASTES_PURE bool swapc(int k, const struct I *p, int i)
{
  return !(0 <= k && k < i) || (p[k].a == cerastes_old(p[k].b) && p[k].t.a == cerastes_old(p[k].t.b));
}
CERASTES_PURE bool rest(int k, const struct I *p, int m, int i)
{
  return !(i <= k && k < m) || (p[k].b == cerastes_old(p[k].b) && p[k].t.b == cerastes_old(p[k].t.b));
}
void good(struct I *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(swapc, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(rest, p, n, i) && cerastes_forall(swapc, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].a = p[i].b; p[i].t.a = p[i].t.b; p[i].b = 1; p[i].t.b = 2; i = i + 1; }
}
