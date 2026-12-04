// audit C-f h14_chk_cast_global: check in a function: (int *)ga
#include <cerastes.h>
CERASTES_PURE bool nonneg2(int i, int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn2(int *a, int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg2, a, n)) { return u == a ? a[0] : -1; }
static int ga[3] = {1, 2, 3};
int g(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(r, cerastes_owns(ga)) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mn2(a, (int *)ga, 3) == -1); return a[0]; }
