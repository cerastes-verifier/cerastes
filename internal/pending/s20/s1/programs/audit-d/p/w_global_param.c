// right
#include <cerastes.h>
struct P { int x; int y; };

struct P ga[3];
void set(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_REQUIRES(p == &ga[0])
  CERASTES_ENSURES(cerastes_owns(ga))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { ga[i].x = 5; p->x = 6; i++; }
}
