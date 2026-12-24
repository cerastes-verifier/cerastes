// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the block of a structure and the value of a member, neither named by the loop: the value clause `s->x == 7` holds at the `return` inside the loop
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return i;
    }
    i++;
  }
  return 0;
}
