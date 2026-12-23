// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/loop_reassigned_param_return.c
// Pins: a callee keeps the cell `*p` just before the `return` inside the loop, so the `ensures` cannot hand it back (the written atom holds it in the loop)
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, flips F1 to F3, answer 1102), before the lowering changes
#include <cerastes.h>

void dispose(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p));

int moved(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  int *q = p;
  p = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*p))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 5) {
      dispose(p);
      return i;  // <- here
    }
    i += 1;
  }
  return n;
}
