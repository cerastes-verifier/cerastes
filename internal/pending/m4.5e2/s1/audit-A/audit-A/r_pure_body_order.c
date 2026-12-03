#include <cerastes.h>
CERASTES_PURE int before(const int *a, const int *b)
{
  return a < b;
}
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && before(p, q))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return 0;
}
