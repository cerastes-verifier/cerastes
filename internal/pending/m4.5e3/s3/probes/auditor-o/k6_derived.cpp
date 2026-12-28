#include <cerastes.h>
struct B { int base; };
struct D : B { int own; };
CERASTES_PURE bool kept(int k, const D *p, int m)
{
  return !(0 <= k && k < m) || p[k].base == cerastes_old(p[k].base);
}
void bad(D *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].base = 0; ++i; }
}
