// audit C-f e19_row3d_var_outer: c[k][1]
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(int k) CERASTES_REQUIRES(0 <= k && k < 2) { int a[4] = {9, 1, 2, 3}; int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}; CERASTES_CHECK(mu(a, c[k][1], 3) == -1); return a[0] + c[0][0][0]; }
int bad(int k) CERASTES_REQUIRES(0 <= k && k < 2) { int a[4] = {9, 1, 2, 3}; int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}; CERASTES_CHECK(mu(a, c[k][1], 3) == 9); /*W L6*/ return a[0] + c[0][0][0]; }
