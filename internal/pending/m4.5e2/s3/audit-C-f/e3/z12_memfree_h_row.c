// audit C-f z12_memfree_h_row: gz(a, m[1], 3): the same with a row
#include <cerastes.h>
CERASTES_PURE bool pz(int i, const int *u, int n) { return !(0 <= i && i < n) || u != 0 || i >= 0; }
CERASTES_PURE int hz(const int *u, int n) CERASTES_REQUIRES(1 <= n && cerastes_forall(pz, u, n)) { return n; }
CERASTES_PURE int gz(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hz(u, n) >= 1) { return u == a ? a[0] : -1; }
int ok(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gz(a, m[1], 3) == -1); return a[0] + m[0][0]; }
int bad(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gz(a, m[1], 3) == 5); /*W L7*/ return a[0] + m[0][0]; }
