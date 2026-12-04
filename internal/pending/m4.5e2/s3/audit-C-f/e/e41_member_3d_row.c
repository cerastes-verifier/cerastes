// audit C-f e41_member_3d_row: s.c[1][0]: a row of a three-dimensional member
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct U { int x; int c[2][2][2]; };
int ok(void)  { int a[4] = {9, 1, 2, 3}; struct U s = {7, {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}}; CERASTES_CHECK(mu(a, s.c[1][0], 3) == -1); return a[0] + s.x; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; struct U s = {7, {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}}; CERASTES_CHECK(mu(a, s.c[1][0], 3) == 9); /*W L7*/ return a[0] + s.x; }
