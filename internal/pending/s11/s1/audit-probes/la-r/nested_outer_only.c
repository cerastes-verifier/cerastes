// Audit LA-r scratch probe (not a test)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);
int f(int n) CERASTES_REQUIRES(0 <= n && n <= 100) {
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(*r == 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n)
    CERASTES_DECREASES(n - j)
    while (j < n) { j++; }
    int k = 0;
    CERASTES_INVARIANT(0 <= k && k <= n)
    CERASTES_INVARIANT(*r >= 1)
    CERASTES_DECREASES(n - k)
    while (k < n) { k++; }
    i++;
  }
  return 0;
}
int g(int n) CERASTES_REQUIRES(0 <= n && n <= 100) CERASTES_ENSURES(r, r == 0) { int *p = (int *)malloc(n * sizeof(int)); free(p); return 0; }
