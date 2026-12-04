// audit C-d item 1 (X1); expected: R
#include <cerastes.h>
CERASTES_PURE bool gq(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[i + 0] - a[i] + a[0]; }
CERASTES_PURE int mq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(gq, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(gq, p, n) && mq(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
