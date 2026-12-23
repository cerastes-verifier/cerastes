// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/jump_break_cell.c
// Pins: 0059 item 6: a `break` out of the loop from the block of an array of structures runs that array's scope exit: a pointer into the array kept past the loop cannot be read. A lowering that drops the scope exit at the `break` verifies this program, and no lint rule reads those rows
#include <cerastes.h>

struct pt {
  int x;
  int y;
};

int probe(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 2)
{
  int i = 0;
  struct pt *p = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct pt a[2];
    a[0].x = 2;
    if (i == 1) {
      p = &a[0];
      break;
    }
    i++;
  }
  return p->x;  // <- here
}
