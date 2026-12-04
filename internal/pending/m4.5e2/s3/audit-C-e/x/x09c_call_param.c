// audit C-d item 1 (X1); expected: V; F L8
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int g(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0]) { (void)n; return a[0]; }
int gm(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n) && minfirst(a, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == minfirst(a, n)) { (void)n; return a[0]; }
int c1(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, p, n) && p[1] <= p[2] && n == 3) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { return g(p + 1, n - 1); }
int c2(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { return g(p + 1, n - 1); /*W: p[i + 1] >= p[1] is not known*/ }
