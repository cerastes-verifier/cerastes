#include <cerastes.h>
CERASTES_PURE bool ord(int i, const int *a, const int *b)
{
  return i < 0 || a < b;
}
int f(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && cerastes_forall(ord, p, q))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return 0;
}
