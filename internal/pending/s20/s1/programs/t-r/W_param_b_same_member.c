#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void f(struct P *p, struct P *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && cerastes_owns(q->y) && p[1].x == 3)
    CERASTES_ENSURES(cerastes_owns_range(p, 3) && cerastes_owns(q->y))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p[i].x = 7;
    i = i + 1;
  }
  CERASTES_CHECK(p[1].x == 3);
}
