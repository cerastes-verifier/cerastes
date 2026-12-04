// audit C-d item 1 (X1); expected: F L9 only
#include <cerastes.h>
CERASTES_PURE bool val(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || (a == b ? a[i] >= 0 : a[i] >= 100); }
CERASTES_PURE int pv(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(val, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {500, 1, 2, 3}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pv(a + 1, a + 1, 3) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
int g(void) { int a[4] = {500, 1, 2, 3}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pv(a + 1, a, 3) == 1) /*W: differ*/ CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
