// audit C-f g05_ptr_array_cast: (int **)pa for int **u
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mpp(const int *a, int **u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int x = 1; int y = 2; int *pa[2] = {&x, &y}; CERASTES_CHECK(mpp(a, (int **)pa, 3) == 9); return a[0] + *pa[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int x = 1; int y = 2; int *pa[2] = {&x, &y}; CERASTES_CHECK(mpp(a, (int **)pa, 3) == -1); /*W L6*/ return a[0] + *pa[0]; }
