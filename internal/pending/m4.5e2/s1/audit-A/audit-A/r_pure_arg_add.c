#include <cerastes.h>
CERASTES_PURE int pick(const int *a, int i)
{
  return i;
}
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 < n && pick(p + 1, 0) == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return 0;
}
