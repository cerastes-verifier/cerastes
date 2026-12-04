// audit C-e addendum: no pointer used as a value: minfirst(q, 1) with no written quantifier over q in g; a call with an array; no offset anywhere
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && n == 1 && minfirst(q, n) >= -5) CERASTES_ENSURES(r, cerastes_reads_range(q, n)) { (void)q; (void)n; return 0; }
int caller(void) { int a[4] = {1, 2, 3, 4}; return g(a, 1) + a[0]; }
