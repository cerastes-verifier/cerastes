// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/loop_below_index.c
// Pins: record 0085 item 6: with the element line in place (v[0].x is kept), a check of v[1].x, the element at the index's entry value, which the loop wrote, is reported
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    i = i + 1;
  }
  CERASTES_CHECK(v[1].x == 0);  // <- here
  return i + v[0].y * 0;
}

int main(void)
{
  return tail() * 0;
}
