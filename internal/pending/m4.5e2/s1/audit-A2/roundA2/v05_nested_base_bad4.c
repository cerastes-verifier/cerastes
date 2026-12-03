#include <cerastes.h>
int ga[4];
int f4(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && ga[3] == 5)
{
  int *q = &ga[3] - 2;
  *q = 5;
  return 0;
}
