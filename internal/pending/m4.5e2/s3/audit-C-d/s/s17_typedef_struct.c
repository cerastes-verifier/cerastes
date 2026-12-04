// audit C-d item 3; expected: R
#include <cerastes.h>
typedef struct { int x; int y; } T;
CERASTES_PURE int pick_t(const T *a, int i) { (void)a; return i; }
int f(T *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*p)) { CERASTES_CHECK(pick_t(p, 1) == 1); return p->x; }
