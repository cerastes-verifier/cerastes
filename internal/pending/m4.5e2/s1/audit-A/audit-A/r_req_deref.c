#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && *(p + 1) == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return p[1];
}
