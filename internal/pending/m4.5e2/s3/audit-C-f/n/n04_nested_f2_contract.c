// audit C-e: the same in an ensures; expected: F L7 only
#include <cerastes.h>
CERASTES_PURE bool taut_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0] || a[i] < b[0]; }
CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(taut_b0, a, b, n)) { return a[0]; }
CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n) { return hh(a, b, n); }
int ok(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[1]; }
int bad(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[0]; /*W L7*/ }
