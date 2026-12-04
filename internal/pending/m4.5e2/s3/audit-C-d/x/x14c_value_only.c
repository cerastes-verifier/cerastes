// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE bool samep(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b; }
CERASTES_PURE int ps(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(samep, a, b, n)) { return a[0]; }
int g(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(ps(a + 1, a + 1, 3) == 1); return a[0]; }
int h(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(ps(a + 1, a, 3) == 1); /*W*/ return a[0]; }
