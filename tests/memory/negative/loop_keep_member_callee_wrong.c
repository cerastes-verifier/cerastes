// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/loop_keep_member_steps.c
// Pins: record 0085 items 3 and 5: the member the loop stores is spared, the member a callee writes is not
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void w(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->y = 7;
}

void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && p[1].y == 3)
    CERASTES_ENSURES(cerastes_owns_range(p, 3))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p[i].x = 0;
    w(&p[1]);
    i = i + 1;
  }
  CERASTES_CHECK(p[1].y == 3);  // <- here
}
