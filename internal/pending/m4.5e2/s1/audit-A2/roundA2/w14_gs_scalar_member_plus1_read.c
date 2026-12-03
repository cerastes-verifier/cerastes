#include <cerastes.h>
struct P { int x; int y; };
struct P gs;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && r == gs.y)
{
  int *q = &gs.x + 1;
  return *q;
}
