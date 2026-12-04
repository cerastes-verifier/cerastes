// audit C-e: a const pointer variable (check); expected F L6 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int ok(void) { int a[4] = {9, 1, 2, 3}; const int *const q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }
int bad(void) { int a[4] = {9, 1, 2, 3}; const int *const q = a + 1; CERASTES_CHECK(mn(q, 3) == 9); /*W L6*/ return a[0]; }
