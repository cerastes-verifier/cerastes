#include <cerastes.h>
long f(int *p, int *e)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == cerastes_old(e - p))
{
  return 0;
}
