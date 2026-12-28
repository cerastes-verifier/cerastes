#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool gt_x(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || a[i] > p->x; }
CERASTES_PREDICATE bool holder(struct P *p) { return cerastes_owns_block(p); }
void f(struct P *p, const int *a, int n)
    CERASTES_REQUIRES(holder(p) && cerastes_reads_range(a, n) && 0 <= n && cerastes_unfolding(holder(p), cerastes_forall(gt_x, a, n, p)))
    CERASTES_ENSURES(holder(p) && cerastes_reads_range(a, n))
{ (void)p; (void)a; (void)n; }
