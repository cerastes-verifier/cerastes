#include <cerastes.h>

struct S { int x; int y; };
int f(struct S *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == (p + 1)->x) { return p[1].x; }
