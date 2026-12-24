// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that holds a `const` global array and has a local `const` array, both read in the loop, beside a block site: the rows of the `return` end the local array's lifetime and hand the block back
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

static const int K[4] = {3, 1, 4, 1};

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 4)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 4)
{
  (void)q;
  const int w[2] = {1, 2};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (K[i] == 4 && w[1] == 2) {
      return i;
    }
    i++;
  }
  return 0;
}
