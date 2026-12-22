// Audit LA-r scratch probe (not a test): one loop whose measure reads the cell pointer and does not decrease (*r is 1: the measure is 0 throughout); termination error at the DECREASES line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);
int f(int n) CERASTES_REQUIRES(0 <= n && n <= 100) {
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES((n - i) * (1 - *r))
  while (i < n) { i++; }
  return 0;
}
int g(int n) CERASTES_REQUIRES(0 <= n && n <= 100) CERASTES_ENSURES(r, r == 0) { int *p = (int *)malloc(n * sizeof(int)); free(p); return 0; }
