#include <cerastes.h>
long f(int *p, const int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return p - q;
}
