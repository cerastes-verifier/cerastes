#include <cerastes.h>
int g[2];
int f(int i)
    CERASTES_REQUIRES(i == -1 && cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  return *(g - i) + (g[1] = 5);
}
