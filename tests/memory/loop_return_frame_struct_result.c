// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure returned by value from inside a loop: its leaves are assigned in the loop, the rows stand after it
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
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
      return v;
    }
    i++;
  }
  return v;
}
