#include <cerastes.h>
CERASTES_PURE bool pos(const int *a, int i)
{
  return *(a + i) > 0;
}
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && cerastes_forall(pos, p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return 0;
}
