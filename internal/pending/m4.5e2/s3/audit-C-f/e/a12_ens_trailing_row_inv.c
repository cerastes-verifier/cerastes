// audit C-f a12_ens_trailing_row_inv: ec(a, m[1], 3) in a loop invariant
#include <cerastes.h>
CERASTES_PURE bool pe(int i, const int *a, const int *u, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0 || u == a; }
CERASTES_PURE int ec(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(pe, a, u, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && ec(a, m[1], 3) == -1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + m[0][0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && ec(a, m[1], 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W L6*/ return a[0] + m[0][0]; }
