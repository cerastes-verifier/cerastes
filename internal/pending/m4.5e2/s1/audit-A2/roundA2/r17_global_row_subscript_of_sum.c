#include <cerastes.h>
int gm[2][3];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm))
{
  int *q = &(gm + 1)[0][1];
  return *q;
}
