// audit C-d item 3; expected: R (nearby: a structure by value)
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int byv(struct P s) { return s.x; }
int f(void) { struct P s = {1, 2}; CERASTES_CHECK(byv(s) == 1); return s.x; }
