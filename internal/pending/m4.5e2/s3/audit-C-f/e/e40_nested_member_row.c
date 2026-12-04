// audit C-f e40_nested_member_row: w.t.m[1]: a row of a matrix member of a member structure
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct T { int x; int m[2][3]; };
struct W { int z; struct T t; };
int ok(void)  { int a[4] = {9, 1, 2, 3}; struct W w = {5, {7, {{1, 2, 3}, {4, 5, 6}}}}; CERASTES_CHECK(mu(a, w.t.m[1], 3) == -1); return a[0] + w.z; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; struct W w = {5, {7, {{1, 2, 3}, {4, 5, 6}}}}; CERASTES_CHECK(mu(a, w.t.m[1], 3) == 9); /*W L8*/ return a[0] + w.z; }
