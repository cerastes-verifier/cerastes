#include <cerastes.h>
CERASTES_PURE bool idx(int i, const int *a, int n)
{
  return i >= 0 || n > 0;
}
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 < n && cerastes_forall(idx, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return 0;
}
