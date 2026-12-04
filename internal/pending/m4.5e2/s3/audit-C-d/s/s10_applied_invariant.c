// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
int f(struct P *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pick_s(p, 1) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return p->x; }
