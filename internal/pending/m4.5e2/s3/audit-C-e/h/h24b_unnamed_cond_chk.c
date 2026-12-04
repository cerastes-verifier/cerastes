// audit C-e: a conditional offset pointer for a parameter the clause does not name (check); not an argument the clause takes: expected F L6 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, c ? a + 1 : a, 3) == (c ? -1 : 9)); return a[0]; }
int bad(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, c ? a + 1 : a, 3) == 9); /*W L6*/ return a[0]; }
