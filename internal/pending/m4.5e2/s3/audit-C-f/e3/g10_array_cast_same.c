// audit C-f g10_array_cast_same: (const int *)a: the array the clause reads, cast, for the unnamed parameter
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, (const int *)a, 3) == 9); return a[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, (const int *)a, 3) == -1); /*W L6*/ return a[0]; }
