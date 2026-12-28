#include <cerastes.h>
CERASTES_PURE bool shifted(int k, const int *p, int lo, int m)
{
  return !(lo <= k && k < m - 1) || p[k + 1] == cerastes_old(p[k]);
}
void bad(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 1000)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(shifted, p, 0, n))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(shifted, p, 0, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i] = p[i - 1]; i = i + 1; }
}
