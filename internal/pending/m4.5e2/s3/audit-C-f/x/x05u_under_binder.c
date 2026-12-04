// audit C-d item 1 (X1); expected: R
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
CERASTES_PURE bool wrap(int i, const int *a, int n) { return !(0 <= i && i < n) || minfirst(a, n) <= a[i]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, p, n) && cerastes_forall(wrap, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
