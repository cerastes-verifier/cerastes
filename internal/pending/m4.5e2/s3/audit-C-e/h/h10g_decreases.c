// audit C-e: in a measure; L5
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i + mn(p + 1, 2)) while (i < 3) { i++; } return p[0]; }
