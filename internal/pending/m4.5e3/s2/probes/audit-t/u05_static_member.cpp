#include <cerastes.h>
#include <stddef.h>
struct Q { int x; static int cnt; };
int Q::cnt = 0;
CERASTES_PURE bool c_pos(int i, const Q *p, int n) { return !(0 <= i && i < n) || p[i].cnt + p[i].x > 0; }
int f(const Q *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(c_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r > 0)
{ (void)n; return p[1].x; }
