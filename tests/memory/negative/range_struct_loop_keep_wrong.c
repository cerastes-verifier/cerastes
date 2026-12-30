// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/range_struct_loop_keep.c
// Pins: record 0085 item 3: the loop writes the member the postcondition asks about
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int c(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && p[1].y == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 0;
    i = i + 1;
  }
  return p[1].y;  // <- here
}
