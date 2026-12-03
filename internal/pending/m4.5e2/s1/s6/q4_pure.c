#include <cerastes.h>

CERASTES_PURE int pick(const int *a, int i)
{
  return i;
}

int ok(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  CERASTES_CHECK(pick(p, 0) == 0);
  return 0;
}

int bad(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  CERASTES_CHECK(pick(p + 1, 0) == 0);
  return 0;
}
