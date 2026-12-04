// audit C-d item 1 (X1); expected: F L6 precondition
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE bool eq7(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 7; }
CERASTES_PURE int pe(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(eq7, a, n)) CERASTES_ENSURES(r, cerastes_forall(ge_first, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && p[0] == 7 && pe(p + 1, n - 1) == 7) /*W: the elements from 1 on are not known to be 7*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
