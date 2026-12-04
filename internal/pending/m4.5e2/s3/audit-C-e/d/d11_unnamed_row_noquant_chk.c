// audit C-e dating: the same row argument for a callee WITHOUT a quantified clause (must be unchanged: verified then F L5)
#include <cerastes.h>
CERASTES_PURE int mv(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return u == a ? a[0] : -1; }
int f(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mv(a, m[1], 3) == -1); return a[0] + m[0][0]; }
int g(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mv(a, m[1], 3) == 9); /*W L5*/ return a[0] + m[0][0]; }
