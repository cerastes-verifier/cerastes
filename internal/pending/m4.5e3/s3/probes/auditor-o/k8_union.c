#include <cerastes.h>
union U { int a; unsigned b; };
struct P { union U u; int x; struct { int in; }; int bf : 3; };
CERASTES_PURE bool kept(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].u.a == cerastes_old(p[k].u.a);
}
void bad(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].u.b = 0; ++i; }
}
