// audit C-f o01_row_once: m[1] in a do-once invariant
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_INVARIANT(mu(a, m[1], 3) == -1) do { a[0] = a[0] + 0; } while (0); return a[0] + m[0][0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_INVARIANT(mu(a, m[1], 3) == 9) do { a[0] = a[0] + 0; } while (0); /*W L6*/ return a[0] + m[0][0]; }
