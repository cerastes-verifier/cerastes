#include <cerastes.h>
CERASTES_PURE long dist(const int *a, const int *b)
{
  return b - a;
}
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && dist(p, q) == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return 0;
}
