// audit C-d item 1 (X1); expected: R
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2s(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, b, a, n)) { return a[0]; }
int f(void) { int a[4] = {9, 5, 0, 0}; int b[3] = {5, 6, 7}; CERASTES_CHECK(m2s(a + 1, b, 3) == 5); return a[0] + b[0]; }
