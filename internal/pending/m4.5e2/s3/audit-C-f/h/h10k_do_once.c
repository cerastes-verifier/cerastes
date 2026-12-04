// audit C-e: a do-once invariant; L5
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_INVARIANT(mn(a + 1, 3) == 1) do { a[0] = 0; } while (0); return a[0]; }
