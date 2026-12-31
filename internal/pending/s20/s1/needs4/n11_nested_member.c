#include <cerastes.h>
struct In { int x; int z; };
struct G { struct In in; int y; };
struct G gs;
void f(struct In *p)
    CERASTES_REQUIRES(cerastes_owns(p->x) && p->x == 7 && cerastes_owns(p->z) && p->z == 8)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(p->z))
{
  if (p == &gs.in) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      gs.in.x = i;
      i = i + 1;
    }
    CERASTES_CHECK(p->z == 8);
    CERASTES_CHECK(p->x == 7);
  }
}
