// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
int f(struct P *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p) && r == 3) { int r = pick_s(p, 3); return r; }
