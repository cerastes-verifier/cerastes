// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/loop_below_range.c
// Pins: record 0085 item 6: a call that owns the held array reaches the leaf, so the loop keeps nothing below the index, and ga[0].x, which the callee writes, is reported
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P ga[4];

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(cerastes_owns(ga))
{
  ga[0].x = 9;
}

void h(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(cerastes_owns(ga))
{
  int i = 1;
  ga[0].x = 3;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    ga[i].x = 7;
    bump();
    i++;
  }
  CERASTES_CHECK(ga[0].x == 3);  // <- here
}

int main(void)
{
  h();
  return 0;
}
