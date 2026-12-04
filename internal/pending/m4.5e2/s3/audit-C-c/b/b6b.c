// audit C-c A.2/A.3: the same with the application at an offset of the second pointer
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int firstnn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int h(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && q == p + 1 && cerastes_forall(nonneg, q + 1, n - 2) && firstnn(q + 1, n - 2) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)q; (void)n; return 0; }
int use(void) { int a[4] = {-1, -2, 3, 4}; return h(a, a + 1, 4); }
int use_w(void) { int a[4] = {1, 2, 3, -4}; return h(a, a + 1, 4); /*W*/ }
