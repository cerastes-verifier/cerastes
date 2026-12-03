#include <cerastes.h>
int f(int *p, int *e)
    CERASTES_REQUIRES(cerastes_owns_range(p, 1))
    CERASTES_DECREASES(e - p)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 1))
{
  return 0;
}
