// audit C-c A.2/A.3: a call whose callee's requires applies a pure function with a quantified clause to a SECOND pointer parameter (no atom of its own); the caller passes a derived base
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int firstnn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int h(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && q == p + 1 && cerastes_forall(nonneg, q, n - 1) && firstnn(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)q; (void)n; return 0; }
int use(void) { int a[4] = {-1, 2, 3, 4}; return h(a, a + 1, 4); }
int use_w(void) { int a[4] = {1, 2, 3, -4}; return h(a, a + 1, 4); /*W*/ }
