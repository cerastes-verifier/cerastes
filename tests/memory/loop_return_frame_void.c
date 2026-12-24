// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `return;` of a `void` function inside a loop
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

void probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(q))
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && i <= 3)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return;
    }
    i++;
  }
}
