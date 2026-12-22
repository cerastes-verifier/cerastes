// Audit LA-r scratch probe (not a test)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 1);
int f(int n) CERASTES_REQUIRES(0 <= n && n <= 100) {
  int *r = cell();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && *r == 1)
  CERASTES_DECREASES(*r - i)
  while (i < *r) { i++; }
  CERASTES_INVARIANT(0 <= i && i <= 100 && *r == 1)
  CERASTES_DECREASES(100 - i)
  do { i++; } while (i < 50 && *r == 1);
  return 0;
}
int g(int n) CERASTES_REQUIRES(0 <= n && n <= 100) CERASTES_ENSURES(r, r == 0) { int *p = (int *)malloc(n * sizeof(int)); free(p); return 0; }
