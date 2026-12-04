// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
int f(void) { struct P s = {1, 2}; CERASTES_CHECK(pick_s(&s, 1) == 1); return s.x; }
