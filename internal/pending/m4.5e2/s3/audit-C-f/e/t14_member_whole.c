// audit C-f t14_member_whole: s.m: a matrix member whole
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mr(const int *a, int (*u)[3], int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
struct T { int x; int m[2][3]; };
int ok(void)  { int a[4] = {9, 1, 2, 3}; struct T s = {7, {{1, 2, 3}, {4, 5, 6}}}; CERASTES_CHECK(mr(a, s.m, 3) == 9); return a[0] + s.x; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; struct T s = {7, {{1, 2, 3}, {4, 5, 6}}}; CERASTES_CHECK(mr(a, s.m, 3) == -1); /*W L7*/ return a[0] + s.x; }
