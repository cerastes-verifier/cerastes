// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE bool fn(int i, const struct P *a, int n) { (void)a; return !(0 <= i && i < n) || i < n; }
int f(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && cerastes_forall(fn, p, n)) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) { (void)n; return p[0].x; }
