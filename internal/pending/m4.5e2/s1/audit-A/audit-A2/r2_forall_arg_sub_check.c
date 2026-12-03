#include <cerastes.h>
CERASTES_PURE bool idx(int i, const int *a, int n)
{
  return i >= 0 || n > 0;
}
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *e = &p[2];
  CERASTES_CHECK(cerastes_forall(idx, e - 1, 1));
  return 0;
}
