#include <cerastes.h>
CERASTES_PURE bool zero(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
int f(const int *a, int n, int z)
    CERASTES_REQUIRES(n >= 1 && cerastes_reads_range(a, n) && (z > 1 || cerastes_forall(zero, a + 1, n - 1)))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return 0;
}
