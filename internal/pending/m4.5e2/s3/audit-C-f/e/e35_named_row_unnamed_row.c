// audit C-f e35_named_row_unnamed_row: a row for the NAMED parameter and one for the unnamed: rejected
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mu(m[0], m[1], 3) == -1); return m[0][0]; }
int bad(void)  { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mu(m[0], m[1], 3) == 1); /*W L6*/ return m[0][0]; }
