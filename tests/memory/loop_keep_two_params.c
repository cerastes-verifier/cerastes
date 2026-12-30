// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3, rule B: two structure pointers that may be equal: p->x keeps q->y, and does so when p == q
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void maybe_equal(struct P *p, struct P *q)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(q->x) && cerastes_owns(q->y) && q->y == 3)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(q->x) && cerastes_owns(q->y) && q->y == 3)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->x = i;
    i = i + 1;
  }
}

void equal(struct P *p, struct P *q)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(q->y) && p == q && q->y == 3)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_owns(q->y) && q->y == 3)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->x = i;
    i = i + 1;
  }
}
