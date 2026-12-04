// audit C-c A.2/A.3: the first pointer (with the range atom) at an offset in the callee's application; callers with an array, a derived base and a side effect
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int firstnn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int h(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p + 1, n - 1) && firstnn(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int use_ok(void) { int a[5] = {-1, -2, 3, 4, 5}; return h(a + 1, 4); }
int use_w(void) { int a[5] = {1, 2, 3, 4, -5}; return h(a + 1, 4); /*W*/ }
