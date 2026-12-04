// audit C-f g13_ens_array_cast: eu (the clause only in the ensures), (const int *)b
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int eu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(eu(a, (const int *)b, 3) == -1); return a[0] + b[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(eu(a, (const int *)b, 3) == 9); /*W L6*/ return a[0] + b[0]; }
