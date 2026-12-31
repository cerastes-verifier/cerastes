// expect: error postcondition @ L23
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/loop_keeps_before_start.c
// Pins: the page's example with the loop starting at 0: it writes table[0].key, so the header is no longer 100
#include <cerastes.h>

struct entry {
  int key;
  int value;
};

int header_key(void)
    CERASTES_ENSURES(r, r == 100)
{
  struct entry table[4] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}};
  table[0].key = 100;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  for (i = 0; i < 4; ++i) {
    table[i].key = i;
  }
  return table[0].key;
}
