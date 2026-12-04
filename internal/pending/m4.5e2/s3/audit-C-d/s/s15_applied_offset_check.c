// audit C-d item 3; expected: R (the removed self-test case, from C)
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
void f(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 3) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)n; CERASTES_CHECK(pick_s(p + 1, 0) == 0); }
