#include <cerastes.h>
int f(int *p, long k)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return p < (int *)k;
}
