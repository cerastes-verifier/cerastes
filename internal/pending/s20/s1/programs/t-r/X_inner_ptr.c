#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct S { struct T in; int k; };
void f(struct S *p, struct T *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_owns(p->k))
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns(p->k))
{
  if (q == &p->in) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      p->in.x = i; p->in.y = i;
      i = i + 1;
    }
  }
}
