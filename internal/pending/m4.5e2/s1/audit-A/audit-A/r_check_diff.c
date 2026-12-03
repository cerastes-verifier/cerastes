#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  int *q = &p[1];
  CERASTES_CHECK(q - p == 1);
  return 0;
}
