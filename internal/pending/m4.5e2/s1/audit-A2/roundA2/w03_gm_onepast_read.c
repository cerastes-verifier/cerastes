#include <cerastes.h>
int gm[2][3];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm) && r == gm[1][0])
{
  int *q = gm[0] + 3;
  return *q;
}
