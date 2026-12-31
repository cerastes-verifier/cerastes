// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/loop_below_whole.c
// Pins: record 0085 item 6: a whole element stored at the index writes the leaf y of v[1] as well, the element at the index's entry value, which is not kept
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int whole(void)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  struct P s = {9, 9};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i] = s;
    i++;
  }
  CERASTES_CHECK(v[1].y == 4);  // <- here
  return v[0].x;
}

int main(void)
{
  return whole();
}
