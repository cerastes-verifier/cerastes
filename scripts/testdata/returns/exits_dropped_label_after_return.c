// NOT the emitter's text: exits_dropped_label_after_return.vpr(+.map) is the emitter's text of this wrong program (the address of an element of a dead array is handed back) where the block-end exit of `a` is moved before `goto l_ret__1` and both landings' exits of `a` are dropped; Silicon verifies it, the lint must refuse it.
#include <cerastes.h>
#include <stdlib.h>
struct pt { int x; int y; };
int *probe(int n, int k)
    CERASTES_REQUIRES(0 <= n && n <= 3 && 0 <= k && k <= 3)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    {
      struct pt a[2];
      a[0].x = 1;
      int *p = &a[0].x;
      if (k == 1) {
        goto out;
      }
      i = i + a[0].x;
      return NULL;
    out:
      return p;
    }
  }
  return NULL;
}
