#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int px(const struct P *a) CERASTES_REQUIRES(cerastes_reads(*a)) { return a->x; }
CERASTES_PURE int pick(const struct P *a, int i) { return i; }
CERASTES_PURE bool xlt(int i, const struct P *a, int n, int t) { return !(0 <= i && i < n) || a[i].x < t; }
void f(struct P *p, struct P *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && cerastes_forall(xlt, p, n, (&p[1] == q) ? 1 : 2)) { (void)p; (void)q; }
