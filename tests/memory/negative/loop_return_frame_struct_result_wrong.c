// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_struct_result.c
// Pins: the structure returned from inside the loop has `x == 1` and `y == 0`, against `r.x == r.y`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct pt {
  int x;
  int y;
};

struct pt probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && r.x == r.y)
{
  (void)q;
  struct pt v = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && v.x == v.y)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      v.x = 1;
      return v;  // <- here
    }
    i++;
  }
  return v;
}
