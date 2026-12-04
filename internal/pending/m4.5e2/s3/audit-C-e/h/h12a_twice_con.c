// audit C-e: two pointer arguments: p + 1, p + 1 (contract); L5
#include <cerastes.h>
CERASTES_PURE bool nn2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || (a[i] >= 0 && b[i] >= 0); }
CERASTES_PURE int m2n(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(nn2, a, b, n)) { return a[0]; }
int f(const int *p, int n, int c) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && m2n(p + 1, p + 1, 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; (void)c; return 0; }
