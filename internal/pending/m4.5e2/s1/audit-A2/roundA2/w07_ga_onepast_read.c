#include <cerastes.h>
int ga[4];
int gb[4];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga) && cerastes_owns(gb))
    CERASTES_ENSURES(r, cerastes_owns(ga) && cerastes_owns(gb))
{
  int *q = ga + 4;
  return *q;
}
