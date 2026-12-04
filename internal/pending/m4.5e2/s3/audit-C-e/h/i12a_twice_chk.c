// audit C-e: two pointer arguments: a + 1, a + 1 (check); L5
#include <cerastes.h>
CERASTES_PURE bool ge2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[i]; }
CERASTES_PURE int m2g(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge2, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(m2g(a + 1, a + 1, 1) >= 0); return a[0]; }
