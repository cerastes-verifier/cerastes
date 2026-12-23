// Audit LA-r scratch probe (not a test): a read of the cell pointer inside a quantifier body
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);
CERASTES_PURE bool at(int k, const int *a, const int *r, int n)
{
  return !(0 <= k && k < n) || a[k] == *r;
}
int f(int n) CERASTES_REQUIRES(1 <= n && n <= 100) {
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) { return -1; }
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(at, p, r, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i] = 1; i++; }
  free(p);
  return 0;
}
