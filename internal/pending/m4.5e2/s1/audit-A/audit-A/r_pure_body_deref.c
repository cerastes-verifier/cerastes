#include <cerastes.h>
CERASTES_PURE int second(const int *a)
{
  return *(a + 1);
}
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == second(p))
{
  return p[1];
}
