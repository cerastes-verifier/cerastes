#include <cerastes.h>
#include <stdlib.h>
CERASTES_PURE bool pos(int i, const int *b, int n) { return !(0 <= i && i < n) || b[i] > 0; }
int f(const int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(pos, a, 4)) CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && r == 100 / a[0])
{ return 100 / a[0]; }
int f2(const int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(pos, a, 4)) CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && r == 100 / cerastes_old(a[0]))
{ return 100 / a[0]; }
