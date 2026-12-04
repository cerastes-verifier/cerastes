// audit C-e: the bare global array in a contract (the older refusal, for the count)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mnw(int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
static int g[4] = {9, 1, 2, 3};
int f(void) CERASTES_REQUIRES(cerastes_reads(g) && mnw(g, 3) >= 0) CERASTES_ENSURES(r, cerastes_reads(g)) { return g[0]; }
