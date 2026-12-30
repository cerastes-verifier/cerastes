// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/loop_below_index.c
// Pins: record 0085 item 6: the element below the start is really written, through a pointer to v[0].x, so the loop keeps nothing of it and the check is reported
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int *q = &v[0].x;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    *q = 1;
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 0);  // <- here
  return i + v[0].y * 0;
}

int main(void)
{
  return tail() * 0;
}
