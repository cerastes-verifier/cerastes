// audit C-d item 1 (X1): a pointer value at an offset inside the index of an unindexed read; expected: R (forall_shape: the value rule)
#include <cerastes.h>
CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, 2) && 3 <= n && cerastes_forall(gidx, p + 1, q, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, 2)) { (void)p; (void)q; (void)n; return 0; }
