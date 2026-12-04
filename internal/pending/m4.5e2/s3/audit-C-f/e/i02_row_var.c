// audit C-f i02_row_var: m[k] in a loop invariant
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(int k) CERASTES_REQUIRES(0 <= k && k < 2) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mu(a, m[k], 3) == -1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + m[0][0]; }
int bad(int k) CERASTES_REQUIRES(0 <= k && k < 2) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mu(a, m[k], 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W L6*/ return a[0] + m[0][0]; }
