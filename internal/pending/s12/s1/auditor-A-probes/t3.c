// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two `reads` parameters that may alias, both read in the loop, beside a block site the loop does not name; the `return` gives back the amounts and the block, and its value is still `*q`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

int probe(int *b, const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_reads(*p) && cerastes_reads(*q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_reads(*p) && cerastes_reads(*q) && (r == 0 || r == *q))
{
  (void)b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (*p == i) {
      return *q;
    }
    i++;
  }
  return 0;
}
