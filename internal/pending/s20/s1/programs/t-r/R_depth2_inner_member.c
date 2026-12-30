#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct S { struct T in; int k; };
void f(struct S *p, struct S *q)
    CERASTES_REQUIRES(cerastes_owns(p->in.x) && cerastes_owns(q->in.y) && q->in.y == 7)
    CERASTES_ENSURES(cerastes_owns(p->in.x) && cerastes_owns(q->in.y) && q->in.y == 7)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->in.x = i;
    i = i + 1;
  }
}
