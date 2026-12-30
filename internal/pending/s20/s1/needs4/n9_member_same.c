#include <cerastes.h>
struct G { int x; int y; };
struct G gs;
void f(struct G *p)
    CERASTES_REQUIRES(cerastes_owns(p->x) && p->x == 7 && cerastes_owns(p->y) && p->y == 8)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(p->y))
{
  if (p == &gs) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      gs.x = i;
      i = i + 1;
    }
    CERASTES_CHECK(p->x == 7);
  }
}
