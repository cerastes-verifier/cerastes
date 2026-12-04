// audit C-d item 1 (X1); expected: F L7 L8 only
#include <cerastes.h>
CERASTES_PURE bool inc_pos(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] + 1 > 0; }
CERASTES_PURE int pinc(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(inc_pos, a, n)) { return a[0]; }
CERASTES_PURE bool small(int i, const int *a, int n) { return !(0 <= i && i < n) || (0 <= a[i] && a[i] < 100); }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(small, p + 1, n - 1) && pinc(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int g(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(small, p, n - 1) && pinc(p + 1, n - 1) >= 0) /*W: p[n - 1] is not known small*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int h(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(small, p + 1, n - 1) && pinc(p, n) >= 0) /*W: p[0] is not known small*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
