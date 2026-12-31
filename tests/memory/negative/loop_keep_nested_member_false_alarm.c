// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/loop_keep_member_steps.c
// Pins: record 0085 item 3 B: a FALSE ALARM that stays: the innermost steps of p->in.x and p->k are of two structure types, so p->k is lost
#include <cerastes.h>
#include <stddef.h>

struct I {
  int x;
  int y;
};

struct T {
  struct I in;
  int k;
};

void f(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->k = 7;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->in.x = i;
    i = i + 1;
  }
  CERASTES_CHECK(p->k == 7);  // <- here
}
