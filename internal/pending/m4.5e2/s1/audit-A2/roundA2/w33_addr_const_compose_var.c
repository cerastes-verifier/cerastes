#include <cerastes.h>
int gm[2][3];
int f(int i)
    CERASTES_REQUIRES(cerastes_owns(gm) && 0 <= i && i <= 2)
    CERASTES_ENSURES(r, cerastes_owns(gm))
{
  int *q = gm[0] + 2;
  int *e = q + i;
  return *e;
}
