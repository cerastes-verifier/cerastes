// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/loop_below_size_t.c
// Pins: record 0085 item 6: the element at the index's entry value is not below it: v[1].x is written by the first iteration (one past what is kept)
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  size_t i;
  CERASTES_INVARIANT(1U <= i && i <= 4U)
  CERASTES_DECREASES(4U - i)
  for (i = 1U; i < 4U; i++) {
    v[i].x = 7;
  }
  CERASTES_CHECK(v[1].x == 0);  // <- here
  return v[0].x * 0;
}

int main(void)
{
  return tail();
}
