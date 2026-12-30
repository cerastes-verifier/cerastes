// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/loop_keep_held_global_range.c
// Pins: record 0085 item 3: the element of the held global array is written by the loop itself
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct S {
  int n;
  int m;
};

struct P ga[3];

int f(int k)
    CERASTES_REQUIRES(0 <= k && k < 3 && cerastes_owns(ga) && ga[k].y == 7)
    CERASTES_ENSURES(cerastes_owns(ga) && ga[k].y == 7)
{
  struct S s = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[k].y = i;
    i = i + 1;
  }
  CERASTES_CHECK(ga[k].y == 7);  // <- here
  return s.n * 0 + k * 0;
}

int main(void)
{
  ga[1].y = 7;
  return f(1);
}
