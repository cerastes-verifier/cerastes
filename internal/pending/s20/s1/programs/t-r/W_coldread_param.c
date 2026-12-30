#include <cerastes.h>
#include <stddef.h>
struct G { int x; int y; };
void f(struct G *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && *q == 7 && cerastes_owns(p->y))
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns(p->y))
{
  if (q == &p->x) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      p->x = i;
      i = i + 1;
    }
    CERASTES_CHECK(*q == 7);
  }
}
