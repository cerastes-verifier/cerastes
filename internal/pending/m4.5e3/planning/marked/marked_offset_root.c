#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int tail(int *p CERASTES_REF_TO_UNINIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 0)
{
  (void)p;
  (void)n;
  return 0;
}
