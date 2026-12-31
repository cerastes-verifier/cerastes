// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/loop_below_global_main.c
// Pins: record 0085 item 6: with the element line of the global array in place, a check of ga[1].x, which the loop wrote (the element at the index's entry value), is reported
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P ga[4];

int main(void)
{
  ga[0].x = 3;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    ga[i].x = 7;
    i++;
  }
  CERASTES_CHECK(ga[1].x == 0);  // <- here
  return ga[0].y * 0;
}
