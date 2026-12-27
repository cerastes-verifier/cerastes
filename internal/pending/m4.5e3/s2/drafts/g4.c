#include <cerastes.h>
#include <stddef.h>

struct Q { int a[3]; int c; };
struct P { struct Q *q; int v; };
CERASTES_PURE bool f_q(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].q != 0; }
int gq(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(f_q, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1) { (void)p; (void)n; return 1; }
int cq(void) CERASTES_ENSURES(r, r == 1)
{ struct Q u = {{1, 2, 3}, 4}; struct P v[2] = {{&u, 1}, {&u, 2}}; return gq(v, 2); }
