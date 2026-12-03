#include <cerastes.h>
CERASTES_PURE int pick(const int *a, int i)
{
  return i;
}
int f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *e = &p[1];
  CERASTES_CHECK(pick(e - 1, 0) == 0);
  return 0;
}
