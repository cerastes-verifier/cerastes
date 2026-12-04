// audit C-e: an offset pointer for a parameter the clause does not name (check); fail closed expected, L5
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int f(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, a + 1, 3) == -1); (void)c; return a[0]; }
