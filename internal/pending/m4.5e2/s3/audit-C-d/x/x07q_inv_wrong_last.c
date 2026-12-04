// audit C-d item 1 (X1); expected: F L6
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 9, 9, 1}; int b[3] = {5, 0, 0}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && m2(a + 1, b, 3) == 9) /*W: a[3] = 1 < 5*/ CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0] + b[0]; }
