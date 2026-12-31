// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/loop_keep_two_params.c
// Pins: record 0085 item 3, rule B: a FALSE ALARM kept as before (q != p here, since both own x): a store of p->x loses q->x, the same member of one structure type
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void f(struct P *p, struct P *q)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(q->x) && q->x == 5)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(q->x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->x = i;
    i = i + 1;
  }
  CERASTES_CHECK(q->x == 5);  // <- here
}
