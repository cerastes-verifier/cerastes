// audit C-d item 1 (X1); expected: R
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m1(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_b0, a, a, n)) { return a[0]; }
int f(void) { int a[4] = {9, 5, 6, 7}; CERASTES_CHECK(m1(a + 1, 3) == 5); return a[0]; }
