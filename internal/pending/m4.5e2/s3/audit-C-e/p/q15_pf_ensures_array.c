// audit C-e addendum: the application in the ENSURES only of the called function; a call with an array
#include <cerastes.h>
CERASTES_PURE bool same_or_nn(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE int pf(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(same_or_nn, a, b, n)) { return a[0]; }
int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_reads_range(q, n) && pf(q, q, n) >= r) { (void)n; return q[0]; }
int caller(void) { int a[4] = {1, 2, 3, 4}; return g(a, 3) + a[0]; }
