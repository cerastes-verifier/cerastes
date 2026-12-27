#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool pos_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y > 0); }

int b(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(p->x) && cerastes_forall(pos_at, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(p->x) && r == 1)
{ (void)p; return 1; }
