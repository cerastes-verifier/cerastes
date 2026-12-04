// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
void f(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 3 && pick_s(&p[1], 0) == 0) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; (void)n; }
