// audit C-f e25_rowparam_row_var: r[k] of a row parameter
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(int r[][3], int k) CERASTES_REQUIRES(cerastes_reads_range(r, 2) && 0 <= k && k < 2) CERASTES_ENSURES(x, cerastes_reads_range(r, 2)) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, r[k], 3) == -1); return a[0] + r[0][0]; }
int bad(int r[][3], int k) CERASTES_REQUIRES(cerastes_reads_range(r, 2) && 0 <= k && k < 2) CERASTES_ENSURES(x, cerastes_reads_range(r, 2)) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, r[k], 3) == 9); /*W L6*/ return a[0] + r[0][0]; }
