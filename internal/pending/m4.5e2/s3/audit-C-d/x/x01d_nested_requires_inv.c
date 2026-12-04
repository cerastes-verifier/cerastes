// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
CERASTES_PURE int h3(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && n == 1 && minfirst(a, n) >= 0) { return a[0]; }
int f(void) { int a[4] = {9, 1, 2, 3}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && h3(a + 1, 1) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
