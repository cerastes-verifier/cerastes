#include <cerastes.h>
long t1(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == 0)
{
  return p - p;
}
