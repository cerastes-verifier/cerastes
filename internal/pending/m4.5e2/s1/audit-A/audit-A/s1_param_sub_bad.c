#include <cerastes.h>
int f(int *p, unsigned k)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && k <= 4u)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 4))
{
  int *e = p + 4;
  int *q = e - k;
  return *q;
}
