#include <cerastes.h>
struct P { int x; int y; };
struct P gp[2];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(r, cerastes_owns(gp) && r == gp[1].x)
{
  int *q = &gp[0].y + 1;
  return *q;
}
