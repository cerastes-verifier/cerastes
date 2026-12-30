#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct S { struct T g[2]; struct T h[2]; };
void f(struct S *p, struct S *q)
    CERASTES_REQUIRES(cerastes_owns(p->g) && cerastes_owns(q->h) && q->h[1].x == 7)
    CERASTES_ENSURES(cerastes_owns(p->g) && cerastes_owns(q->h) && q->h[1].x == 7)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->g[1].x = i;
    i = i + 1;
  }
}
