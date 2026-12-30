// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/loop_below_nest.c
// Pins: record 0085 item 6: a loop that really writes below its start: the outer loop stores v[i].x from 1, and a loop inside it stores v[n].x from 0, another index of the same leaf, so the outer loop keeps nothing and the check of v[0].x is reported
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  int n = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    v[i].x = 7;
    n = 0;
    CERASTES_INVARIANT(0 <= n && n <= 2)
    CERASTES_DECREASES(2 - n)
    while (n < 2) {
      v[n].x = 5;
      n++;
    }
    i++;
  }
  CERASTES_CHECK(v[0].x == 0);  // <- here
  return v[0].y * 0;
}

int main(void)
{
  return tail();
}
