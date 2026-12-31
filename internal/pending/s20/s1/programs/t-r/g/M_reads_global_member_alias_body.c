#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
struct S gs;
void f(int *p, struct S *q)
    CERASTES_REQUIRES(cerastes_reads(gs.y) && cerastes_reads(*p) && cerastes_owns(q->x) && gs.y == 5)
    CERASTES_ENSURES(cerastes_reads(gs.y) && cerastes_reads(*p) && cerastes_owns(q->x))
{
  if (p == &gs.y) {
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    q->x = i;
    i = i + 1;
  }
    CERASTES_CHECK(*p == 5 && gs.y == 5);
  }
}
