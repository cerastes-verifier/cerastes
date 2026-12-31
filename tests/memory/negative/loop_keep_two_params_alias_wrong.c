// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/loop_keep_two_params.c
// Pins: record 0085 item 3, rule B: the same member through the other pointer (p == q) is written and is lost
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void f(struct P *p, struct P *q)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(q->y) && p == q && q->y == 3)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(q->y))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->y = 9;
    i = i + 1;
  }
  CERASTES_CHECK(q->y == 3);  // <- here
}
