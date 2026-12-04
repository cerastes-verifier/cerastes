// audit C-f a01_ens_named_bare: en(a, 3): the clause in the ensures, a bare array
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int en(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return a[0]; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(en(a, 3) == 9); return a[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(en(a, 3) == 1); /*W L6*/ return a[0]; }
