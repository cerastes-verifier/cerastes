// audit C-e: the workaround over a global array in main: a pointer variable; expected F L7 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mnw(int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
static int g[4] = {9, 1, 2, 3};
int main(void) { int *q = g + 1; CERASTES_CHECK(mnw(q, 3) == 1); return 0; }
int other(void) CERASTES_REQUIRES(cerastes_reads(g)) CERASTES_ENSURES(r, cerastes_reads(g)) { int *q = g + 1; CERASTES_CHECK(mnw(q, 3) == 1); /*W L7: the contents are not known here*/ return 0; }
