// audit C-e: a global array plus a constant in a check of main; L6
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mnw(int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
static int g[4] = {9, 1, 2, 3};
int main(void) { CERASTES_CHECK(mnw(g + 1, 3) == 1); return 0; }
