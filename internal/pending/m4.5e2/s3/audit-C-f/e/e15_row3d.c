// audit C-f e15_row3d: c[1][0] of int c[2][2][2]
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}; CERASTES_CHECK(mu(a, c[1][0], 3) == -1); return a[0] + c[0][0][0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}; CERASTES_CHECK(mu(a, c[1][0], 3) == 9); /*W L6*/ return a[0] + c[0][0][0]; }
