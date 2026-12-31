// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/loop_keep_global_elem.c
// Pins: record 0085 item 3: an index is not compared, so g[i].y loses g[1].y
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct P g[3];

int main(void)
{
  g[1].y = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i].y = i;
    i = i + 1;
  }
  CERASTES_CHECK(g[1].y == 5);  // <- here
  return 0;
}
