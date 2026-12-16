#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nz(int k, const char *a, int n) { return !(0 <= k && k < n) || a[k] != 0; }
void fill(char *dst, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_forall(nz, dst, n))
{
  int i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(nz, dst, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { dst[i] = 1; i++; }
}
