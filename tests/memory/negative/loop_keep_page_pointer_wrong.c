// expect: error postcondition @ L43
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/loop_keeps_members.c
// Pins: the page's example: the loop writes the member y through p, so neither p->y nor q->y is known
#include <cerastes.h>

struct tally {
  int a[4];
  int n;
};

struct point {
  int x;
  int y;
};

int third(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct tally s = {{1, 2, 3, 4}, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    i += 1;
  }
  return s.a[2];
}

int follow(struct point *p, const struct point *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, r == cerastes_old(q->y) && p->y == cerastes_old(p->y) && q->y == r)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 10)
  CERASTES_DECREASES(10 - i)
  while (i < 10) {
    p->y = i;
    i += 1;
  }
  return q->y;  // <- here
}
