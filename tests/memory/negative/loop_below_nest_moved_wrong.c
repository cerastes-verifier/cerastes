// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/loop_below_nest_moved.c
// Pins: record 0085 item 6: with the lines of the nest in place, a check of v[1].x, which the outer loop wrote (the element at its entry value of the index), is reported
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int two(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  int j = 0;
  int n = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= n && n <= 2)
  CERASTES_DECREASES(2 - n)
  while (n < 2) {
    if (i < 3) {
      v[i].x = 5;
    }
    j = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (i < 3) {
        i = i + 1;
      }
      j = j + 1;
    }
    n = n + 1;
  }
  CERASTES_CHECK(v[1].x == 0);  // <- here
  return v[0].x;
}

int main(void)
{
  return two();
}
