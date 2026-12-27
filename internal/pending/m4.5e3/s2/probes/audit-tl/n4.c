#include <cerastes.h>
#include <stddef.h>

struct T { int x; int y; };
struct V { struct T *t; int k; };
CERASTES_PURE bool x_pos(int i, const struct T *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int f(const struct T *p, int n, struct V *v)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_owns(*v) && v->t != NULL && cerastes_owns(*v->t) && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_owns(*v) && 0 < r)
{ (void)n; v->k = 1; return p[0].x; }
