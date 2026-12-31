// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/loop_keep_bare_pointer.c
// Pins: record 0085 item 4: `q == &gs.x` and a loop that stores `gs.x`: `*q` is lost
#include <cerastes.h>
#include <stddef.h>

struct G {
  int x;
  int y;
};

struct G gs;

void f(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && *q == 7)
    CERASTES_ENSURES(cerastes_owns(*q))
{
  if (q == &gs.x) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      gs.x = i;
      i = i + 1;
    }
    CERASTES_CHECK(*q == 7);  // <- here
  }
}
