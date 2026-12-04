// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
#include <stddef.h>
int f(void) { CERASTES_CHECK(pick_s(NULL, 1) == 1); return 0; }
