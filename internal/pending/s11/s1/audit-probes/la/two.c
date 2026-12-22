// Scratch probe of Audit LA (not a test): lint-owner's twin2.c with a second pointer local of the same type, so the
// read chain of `*r` has two cell-place arms. `*r` is 1 and the invariant says 0: invariant-entry at the `*r == 0` line.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);
int f(int n) CERASTES_REQUIRES(0 <= n && n <= 100) {
  int *r = cell();
  int *t = cell();
  if (t == r) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*t == 1)
  CERASTES_INVARIANT(*r == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}
int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
