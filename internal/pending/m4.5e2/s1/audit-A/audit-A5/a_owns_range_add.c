#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  return p[1];
}
