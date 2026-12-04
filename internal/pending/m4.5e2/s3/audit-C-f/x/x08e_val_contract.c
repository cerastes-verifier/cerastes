// audit C-d item 1 (X1); expected: F L7 L8 L9 only
#include <cerastes.h>
CERASTES_PURE bool val(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || (a == b ? a[i] >= 0 : a[i] >= 100); }
CERASTES_PURE int pv(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(val, a, b, n)) { return a[0]; }
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && pv(p + 1, &p[1], n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int g(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && pv(p, p + 1, n - 1) >= 0) /*W: differ*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int h(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && pv(p + 2, p + 1, n - 2) >= 0) /*W: differ*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int k(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && cerastes_forall(nonneg, p, n) && pv(p + 1, q + 1, n - 1) >= 0) /*W: p and q are not known equal*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { (void)p; (void)q; (void)n; return 0; }
