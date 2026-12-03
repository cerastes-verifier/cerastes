#include <cerastes.h>
int gm[2][3];
int rowf(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n))
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  return 0;
}
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm))
{
  return rowf(gm + 1, 1);
}
