// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `return` inside a loop hands back the place of a parameter the function assigns, with no atom written in the loop's invariant (was the pinned false alarm of 0040 item 5): the return's rows stand after the loop
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, flips F1 to F3, answer 1102), before the lowering changes
#include <cerastes.h>

int moved(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  int *q = p;
  p = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 5) {
      return i;
    }
    i += 1;
  }
  return n;
}
