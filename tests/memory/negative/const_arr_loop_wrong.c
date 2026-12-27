// expect: error invariant-preserved @ L22
// mode: c23, c++20
// twin: tests/memory/const_arr_loop.c
// Pins: the loop invariant claims the wrong partial sum of a member over an array of structures
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};

int total(void)
    CERASTES_ENSURES(r, r == 6)
{
  int out = 0;
  int *p = &out;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && p == &out && out == (i == 0 ? 0 : i == 1 ? 2 : 4))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *p = *p + T[i].x;
    i = i + 1;
  }
  return out + 2;
}

int main(void)
{
  return 0;
}
