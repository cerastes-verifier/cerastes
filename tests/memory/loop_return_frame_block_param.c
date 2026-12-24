// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `return` inside a loop hands back the block of a parameter the loop does not name: the return's rows stand after the loop, where the block site is held again
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  (void)q;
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
