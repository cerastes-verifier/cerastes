#include <cerastes.h>
int g;
int h;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns(h))
    CERASTES_ENSURES(r, cerastes_owns(g) && cerastes_owns(h) && r == h)
{
  int *e = &g + 1;
  return *e;
}
