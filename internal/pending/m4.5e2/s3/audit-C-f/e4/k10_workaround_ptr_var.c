// audit C-f k10: F1's workaround: a pointer variable set to the array, for the unnamed parameter; expected: F L6 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(void) { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; const int *q = b; CERASTES_CHECK(mu(a, q, 3) == -1); return a[0] + b[0]; }
int bad(void) { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; const int *q = b; CERASTES_CHECK(mu(a, q, 3) == 9); /*W L6*/ return a[0] + b[0]; }
