#include <cerastes.h>
#include <stddef.h>
struct two { int a[4]; int b[4]; };
CERASTES_PURE bool nxt(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i + 1] > 0; }
CERASTES_PURE bool from1(int i, const int *a, int n) { return !(1 <= i && i < n) || a[i] > 0; }
int g2(const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(q, 4))
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(from1, q, 4))
{ (void)q; return 1; }
