#include <cerastes.h>
long f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return (void *)&p[1] - (void *)p;
}
