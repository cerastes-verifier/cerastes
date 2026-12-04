// audit C-f a03_ens_named_row: en(m[1], 3): named by the atom, a row: rejected
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int en(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return a[0]; }
int ok(void)  { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(en(m[1], 3) == 4); return m[0][0]; }
int bad(void)  { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(en(m[1], 3) == 1); /*W L6*/ return m[0][0]; }
