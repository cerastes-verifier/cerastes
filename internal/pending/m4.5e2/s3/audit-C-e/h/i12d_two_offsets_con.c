// audit C-e: two pointer arguments: p + 1, &p[2] (contract); L5
#include <cerastes.h>
CERASTES_PURE bool ge2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[i]; }
CERASTES_PURE int m2g(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge2, a, b, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && m2g(p + 1, &p[2], 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
