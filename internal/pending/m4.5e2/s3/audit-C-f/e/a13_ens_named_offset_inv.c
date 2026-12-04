// audit C-f a13_ens_named_offset_inv: en(a + 1, 2) in a loop invariant: rejected
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int en(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return a[0]; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && en(a + 1, 2) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && en(a + 1, 2) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W L6*/ return a[0]; }
