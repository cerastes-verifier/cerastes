// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/loop_below_from_zero.c
// Pins: record 0085 item 6: the outer loop keeps what lies below 1, not v[1].x, which it writes; the loop from 0 inside it, over another array, adds nothing to what is kept
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int nest(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  struct P w[3] = {{1, 1}, {1, 1}, {1, 1}};
  int i = 1;
  int j = 0;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    CERASTES_INVARIANT(0 <= j && j <= 3)
    CERASTES_DECREASES(3 - j)
    for (j = 0; j < 3; j++) {
      w[j].x = j;
    }
    i++;
  }
  CERASTES_CHECK(v[1].x == 0);  // <- here
  return v[0].x + w[0].y * 0;
}

int main(void)
{
  return nest();
}
