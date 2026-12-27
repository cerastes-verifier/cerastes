#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool le2(int i, const struct P *a, const struct P *b, int n) { return !(0 <= i && i < n) || a[i].x <= b[i].x; }
CERASTES_PURE bool pick(int i, const struct P *p, int n, int k) { return !(0 <= i && i < n) || (k != 0 ? p[i].x : p[i].y) > 0; }

int f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 3 && cerastes_forall(le2, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{ (void)n; return p[2].x <= p[0].x; }
