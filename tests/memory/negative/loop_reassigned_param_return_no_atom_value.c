// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/loop_reassigned_param_return_no_atom.c
// Pins: the `ensures` says the result is `n`, but the `return` inside the loop gives 5
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, flips F1 to F3, answer 1102), before the lowering changes
#include <cerastes.h>

int moved(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == n)
{
  int *q = p;
  p = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 5) {
      return i;  // <- here
    }
    i += 1;
  }
  return n;
}
