#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
struct S { int x; int arr[2]; struct { int arr[2]; } in; };
void f(struct S *sp, int (*m)[2], int c)
  CERASTES_REQUIRES(cerastes_owns_block(sp))
{
  struct S *lp = sp;
  ;

  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  CERASTES_INVARIANT(cerastes_forall(nonneg, lp->arr, 0))
  while (k < 2) { k = k + 1; }
  (void)lp;
}
