// audit C-f e34_row_and_offset: a row and `b + 1` for two unnamed parameters: rejected
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mw(const int *a, const int *u, const int *w, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == w ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mw(a, m[1], b + 1, 3) == -1); return a[0] + m[0][0] + b[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int b[3] = {1, 2, 3}; CERASTES_CHECK(mw(a, m[1], b + 1, 3) == 9); /*W L6*/ return a[0] + m[0][0] + b[0]; }
