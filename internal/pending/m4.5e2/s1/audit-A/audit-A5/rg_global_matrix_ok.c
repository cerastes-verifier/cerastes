#include <cerastes.h>
int gm[2][3];
int f(void)
    CERASTES_REQUIRES(cerastes_reads(gm))
    CERASTES_ENSURES(r, cerastes_reads(gm) && r == gm[1][2])
{
  int *e = gm[1] + 3;
  return *(e - 1);
}
