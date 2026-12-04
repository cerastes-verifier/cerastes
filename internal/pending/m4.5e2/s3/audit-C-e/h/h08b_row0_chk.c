// audit C-e: row 0 of a matrix as the argument (check)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int ok(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(m[0], 3) == 1); return m[0][0]; }
int bad(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(m[0], 3) == 4); /*W L6*/ return m[0][0]; }
