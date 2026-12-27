// expect: error invariant-preserved @ L19
// mode: c23, c++20
// twin: tests/memory/const_arr_local_loop.c
// Pins: the loop invariant claims the wrong partial sum of a frozen array of structures
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int main(void)
{
  const struct P t[2] = {{1, 2}, {3, 4}};
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && s == (i == 0 ? 0 : i == 1 ? 1 : 4))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    s = s + t[i].y;
    i = i + 1;
  }
  return s;
}
