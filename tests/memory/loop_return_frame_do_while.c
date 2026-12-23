// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `return` inside a `do … while`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 1 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i < n)
  CERASTES_DECREASES(n - i)
  do {
    if (i == 3) {
      return i;
    }
    i++;
  } while (i < n);
  return 0;
}
