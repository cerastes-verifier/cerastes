// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_struct_value.c
// Pins: the member is changed before the loop, so `s->x == 7` is false at the `return` inside the loop (restored before the other return)
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct pt {
  int x;
  int y;
};

int probe(struct pt *s, int n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= n && n <= 10 && s->x == 7)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && s->x == 7 && 0 <= r && r <= 10)
{
  (void)s;
  s->x = 8;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return i;  // <- here
    }
    i++;
  }
  s->x = 7;
  return 0;
}
