// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pp(struct P *const *a, int i) { (void)a; return i; }
int f(struct P **q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { CERASTES_CHECK(pp(q, 1) == 1); return 0; }
