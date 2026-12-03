#include <cerastes.h>
int ga[4];
int gm[2][3];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && r == 5)
{
  int *q = ga + 2;
  *q = 5;
  return ga[2];
}
int g2(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm) && r == 9)
{
  int *e = gm[1] + 2;
  *e = 9;
  return gm[1][2];
}
int g3(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm))
{
  int *e = gm[1] + 3;
  int *d = e - 3;
  *d = 4;
  return gm[1][0];
}
