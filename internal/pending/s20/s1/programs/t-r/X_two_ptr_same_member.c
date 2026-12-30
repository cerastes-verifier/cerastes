#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void f(struct P *p, struct P *q)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(q->x) && cerastes_owns(q->y) && q->y == 3)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(q->x) && cerastes_owns(q->y) && q->y == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->x = i;
    i = i + 1;
  }
}
