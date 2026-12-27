#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
CERASTES_PREDICATE bool holder(struct P *p) { return cerastes_owns_block(p); }
void f(struct P *p)
    CERASTES_REQUIRES(holder(p) && cerastes_unfolding(holder(p), cerastes_forall(x_pos, p, 1)))
    CERASTES_ENSURES(holder(p) && cerastes_unfolding(holder(p), cerastes_forall(x_div, p, 1)))
{ CERASTES_UNFOLD(holder(p)); p->x = 0; CERASTES_FOLD(holder(p)); }
