// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an array of structures that is in scope at one `return` inside a loop and out of scope at a second one, each in a loop of its own: each landing ends the lifetimes of its own blocks
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct pt {
  int x;
  int y;
};

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 4)
{
  (void)q;
  {
    struct pt a[2];
    a[0].x = 0;
    a[0].y = 0;
    a[1].x = 0;
    a[1].y = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n)
    CERASTES_DECREASES(n - i)
    while (i < n) {
      if (i == 2) {
        return 1;
      }
      i++;
    }
    if (a[0].x != 0) {
      return 0;
    }
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) {
    if (j == 4) {
      return 4;
    }
    j++;
  }
  return 0;
}
