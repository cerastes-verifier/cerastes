// audit C-c A.2: a quantifier at an offset in a loop invariant. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
int f(void) { int a[4] = {9, 1, 2, 3}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(le2, a + 1, a + 2, 2)) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { a[2] = 0; i++; }
  return a[0]; }
