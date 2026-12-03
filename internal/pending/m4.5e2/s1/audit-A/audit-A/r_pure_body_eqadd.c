#include <cerastes.h>
CERASTES_PURE int next_is(const int *a, const int *b)
{
  return b == a + 1;
}
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && next_is(p, q))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return 0;
}
