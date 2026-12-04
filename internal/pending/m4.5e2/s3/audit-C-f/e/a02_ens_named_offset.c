// audit C-f a02_ens_named_offset: en(a + 1, 2): named by the atom, an offset: rejected
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int en(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return a[0]; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(en(a + 1, 2) == 1); return a[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(en(a + 1, 2) == 9); /*W L6*/ return a[0]; }
