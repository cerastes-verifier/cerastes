#include <cerastes.h>
struct S { int x; int y; };
struct S gs;
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(p->y))
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(p->y))
{
  if (p == &gs) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      struct S t = {i, i};
      gs = t;
      i = i + 1;
    }
  }
}
