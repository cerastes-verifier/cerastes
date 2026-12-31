#include <cerastes.h>
struct S { int x; int y; };
struct S gs;
void h(void)
    CERASTES_REQUIRES(cerastes_owns(gs.x))
    CERASTES_ENSURES(cerastes_owns(gs.x))
{
  gs.x = 9;
}
void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(p->x))
    CERASTES_ENSURES(cerastes_owns(p->x))
{
  if (p == &gs) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      h();
      i = i + 1;
    }
  }
}
