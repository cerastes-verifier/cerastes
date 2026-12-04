// audit C-e: the invariant workaround, wrong; expected: F L5
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int bad(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mn(q, 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }
