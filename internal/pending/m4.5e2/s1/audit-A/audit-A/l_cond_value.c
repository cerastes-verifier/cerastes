#include <cerastes.h>
int f(int *p, int c)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  int *q = c ? p + 1 : p + 2;
  return *q;
}
