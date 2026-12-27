#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct G { int a[3]; int k; }; struct G gs;
CERASTES_PURE bool x_pos(int i, const struct T *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
void f(const struct T *p, const struct T *q)
    CERASTES_REQUIRES(cerastes_reads(gs) && (gs.a[1] <= 0 || cerastes_reads(*q)) && gs.a[1] > 0 && q == p && cerastes_forall(x_pos, p, 1))
{ }
