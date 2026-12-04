// audit C-f z10_req_apply_unnamed_row: gu(a, m[1], 3): g without a clause of its own, a row for its unnamed parameter; expected: F L7 only
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int hq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(taut, a, n)) { return a[0]; }
CERASTES_PURE int gu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hq(a, n) >= 5) { return u == a ? a[0] : -1; }
int ok(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gu(a, m[1], 3) == -1); return a[0] + m[0][0]; }
int bad1(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gu(a, m[1], 3) == 5); /*W L7*/ return a[0] + m[0][0]; }
