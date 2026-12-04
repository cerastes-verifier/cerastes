// audit C-e: a conditional argument, both arms at an offset (check); the application is at L5
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int f(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mn(c ? a + 1 : a + 1, 2) >= 0); (void)c; return a[0]; }
