// audit C-f p04_amp_ptr: &q of a pointer local
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mpp(const int *a, int **u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int x = 1; int *q = &x; CERASTES_CHECK(mpp(a, &q, 3) == 9); return a[0] + *q; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int x = 1; int *q = &x; CERASTES_CHECK(mpp(a, &q, 3) == -1); /*W L6*/ return a[0] + *q; }
