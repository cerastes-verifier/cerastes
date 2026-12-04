#include <cerastes.h>
struct P { int x; int y; };
int f(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) { struct P *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == p + i) CERASTES_DECREASES((&p[3] == q) ? 0 : 3 - i) while (i < 3) { q++; i++; } return 0; }
