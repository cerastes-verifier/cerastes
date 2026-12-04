// audit C-f t08_rowparam_whole: the row parameter r forwarded
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mr(const int *a, int (*u)[3], int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int ok(int r[][3]) CERASTES_REQUIRES(cerastes_reads_range(r, 2)) CERASTES_ENSURES(x, cerastes_reads_range(r, 2)) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mr(a, r, 3) == 9); return a[0] + r[0][0]; }
int bad(int r[][3]) CERASTES_REQUIRES(cerastes_reads_range(r, 2)) CERASTES_ENSURES(x, cerastes_reads_range(r, 2)) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mr(a, r, 3) == -1); /*W L6*/ return a[0] + r[0][0]; }
