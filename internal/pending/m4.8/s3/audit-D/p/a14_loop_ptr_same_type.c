#include <cerastes.h>
struct p2 { int x; int y; };
struct other { int k; };
int f(struct p2 *p, struct p2 *q, struct other *o)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_owns(*o))
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*q) && cerastes_owns(*o) && r == cerastes_old(q->x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { p->x = i; i += 1; }
  return q->x;
}
