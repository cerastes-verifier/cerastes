#include <cerastes.h>
int ga[4];
void set(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q) && *q == 7)
{
  *q = 7;
}
int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && r == 7)
{
  set(ga + 2);
  return ga[2];
}
