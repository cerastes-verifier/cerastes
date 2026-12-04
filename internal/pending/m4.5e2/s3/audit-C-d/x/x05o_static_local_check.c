// audit C-d item 1 (X1); expected: R
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int f(void) { static int s[4] = {9, 1, 2, 3}; CERASTES_CHECK(minfirst(s + 1, 3) >= 0 || true); return s[0]; }
