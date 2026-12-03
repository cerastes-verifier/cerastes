#include <cerastes.h>
#include <stddef.h>
long f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  int *z = NULL;
  return p - z;
}
