#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct S { struct T a; struct T b; };
void f(struct S *p, struct S *q)
    CERASTES_REQUIRES(cerastes_owns(p->a.x) && cerastes_owns(q->b.x) && q->b.x == 7)
    CERASTES_ENSURES(cerastes_owns(p->a.x) && cerastes_owns(q->b.x) && q->b.x == 7)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->a.x = i;
    i = i + 1;
  }
}
