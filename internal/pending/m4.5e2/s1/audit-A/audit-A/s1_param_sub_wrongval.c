#include <cerastes.h>
int f(int *p, unsigned k)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && 1u <= k && k <= 4u)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 4) && r == p[k - 1])
{
  int *e = p + 4;
  int *q = e - k;
  return *q;
}
