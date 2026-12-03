#include <cerastes.h>
int ga[4];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && r == ga[3])
{
  int *q = ga + 4;
  int *e = q - 1;
  return *e;
}
