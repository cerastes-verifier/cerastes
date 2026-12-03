#include <cerastes.h>
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && q - p == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return p[1];
}
