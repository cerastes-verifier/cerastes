// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/loop_keep_member_steps.c
// Pins: record 0085 item 3, rule B: an index is not compared: p[i].x reaches p[1].x
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && p[1].x == 3)
    CERASTES_ENSURES(cerastes_owns_range(p, 3))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p[i].x = 7;
    i = i + 1;
  }
  CERASTES_CHECK(p[1].x == 3);  // <- here
}
