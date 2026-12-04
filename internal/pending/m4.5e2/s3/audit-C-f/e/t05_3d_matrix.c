// audit C-f t05_3d_matrix: c[1] of int c[2][2][3]
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mr(const int *a, int (*u)[3], int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int c[2][2][3] = {{{1, 2, 3}, {3, 4, 5}}, {{5, 6, 7}, {7, 8, 9}}}; CERASTES_CHECK(mr(a, c[1], 3) == 9); return a[0] + c[0][0][0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int c[2][2][3] = {{{1, 2, 3}, {3, 4, 5}}, {{5, 6, 7}, {7, 8, 9}}}; CERASTES_CHECK(mr(a, c[1], 3) == -1); /*W L6*/ return a[0] + c[0][0][0]; }
