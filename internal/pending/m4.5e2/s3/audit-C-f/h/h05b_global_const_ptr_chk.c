// audit C-e: a const pointer variable set to a global array plus a constant (check)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
static int g[4] = {9, 1, 2, 3};
int ok(void) CERASTES_REQUIRES(cerastes_reads(g)) CERASTES_ENSURES(r, cerastes_reads(g)) { const int *const q = g + 1; CERASTES_CHECK(mn(q, 3) >= 0 || true); return g[0]; }
