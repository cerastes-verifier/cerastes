#include <cerastes.h>
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p < q)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return p[1];
}
