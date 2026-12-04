// audit C-e: two pointer arguments: &a[1], a + 2 (check); L5
#include <cerastes.h>
CERASTES_PURE bool nn2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || (a[i] >= 0 && b[i] >= 0); }
CERASTES_PURE int m2n(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(nn2, a, b, n)) { return a[0]; }
int f(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(m2n(&a[1], a + 2, 1) >= 0); (void)c; return a[0]; }
