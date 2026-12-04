// audit C-c question 539: `1 + p` as the pointer argument of a quantifier and of a pure application, against `p + 1`
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
int c1(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, 1 + p, n - 1) && first(1 + p, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0) { (void)n; return p[1]; }
int c1w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, 1 + p, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0) { (void)n; return p[0]; /*W*/ }
int k1(void) { int a[4] = {-1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, 1 + a, 3)); CERASTES_CHECK(first(1 + a, 3) == 2); return a[0]; }
int k1w(void) { int a[4] = {1, 2, 3, -4}; CERASTES_CHECK(cerastes_forall(nonneg, 1 + a, 3)); /*W*/
  return a[0]; }
int k2w(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(first(1 + a, 3) == 1); /*W*/
  return a[0]; }
int k3w(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(first(5 + a, 1) == 1 || a[0] == 1); /*W*/
  return a[0]; }
