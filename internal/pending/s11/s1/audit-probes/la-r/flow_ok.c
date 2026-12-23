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
    i++;
    if (i == 3) { continue; }
    if (i == 7) { break; }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n)
    CERASTES_INVARIANT(*r == 1)
    CERASTES_DECREASES(n - j)
    while (j < n) { j++; if (j == 2) { continue; } }
  }
  CERASTES_INVARIANT(0 <= i && i <= n && *r == 1)
  CERASTES_DECREASES(n - i)
  for (; i < n; i++) { if (*r != 1) { return 1; } }
  return 0;
}
int g(int n) CERASTES_REQUIRES(0 <= n && n <= 100) CERASTES_ENSURES(r, r == 0) { int *p = (int *)malloc(n * sizeof(int)); free(p); return 0; }
