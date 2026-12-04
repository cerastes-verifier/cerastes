// audit C-d item 1 (X1): a pointer argument at an offset used as a VALUE inside the index of an unindexed read of another, bare pointer; expected: exit 3?
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[(a == b) ? 1 : 0]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
CERASTES_PURE bool ge5(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 5; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, 2) && 3 <= n && cerastes_forall(ge5, p, n) && q[0] == 5 && q[1] == 5 && mi(p + 1, q, n - 1) >= 5) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, 2)) { (void)p; (void)q; (void)n; return 0; }
