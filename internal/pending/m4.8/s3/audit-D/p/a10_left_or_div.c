#include <cerastes.h>
CERASTES_PURE bool zero(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
int f(const int *a, int n, int z)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n) && (cerastes_forall(zero, a, n) || 10 / z > 1))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return 0;
}
