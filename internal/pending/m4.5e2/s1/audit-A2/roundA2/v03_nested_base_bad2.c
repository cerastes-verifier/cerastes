#include <cerastes.h>
int ga[4];
int f2(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && ga[2] == 5)
{
  int *q = (ga + 1) + 2;
  *q = 5;
  return 0;
}
