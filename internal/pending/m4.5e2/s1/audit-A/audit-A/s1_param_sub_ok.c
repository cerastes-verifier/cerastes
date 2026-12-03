#include <cerastes.h>
int f(int *p, unsigned k)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && 1u <= k && k <= 4u)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 4) && r == p[4 - k])
{
  int *e = p + 4;
  int *q = e - k;
  return *q;
}
