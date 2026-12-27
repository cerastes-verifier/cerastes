#include <cerastes.h>
#include <stddef.h>

struct In { int a; int b; };
struct Q { struct In in; int c; };
struct P { struct Q *q; int v; };
CERASTES_PURE bool f_q(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].q != 0; }
int gq(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(f_q, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1) { (void)p; (void)n; return 1; }
