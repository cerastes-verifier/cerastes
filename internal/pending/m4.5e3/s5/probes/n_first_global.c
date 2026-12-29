#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int least(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(ge_first, a, n))
{ return a[0]; }
int limit[4];
int f(void) CERASTES_REQUIRES(cerastes_reads(limit) && cerastes_forall(ge_first, limit, 4)) CERASTES_ENSURES(r, cerastes_reads(limit) && r == 0)
{ CERASTES_CHECK(least(limit, 4) == limit[0]); return 0; }
