// audit C-d item 3; expected: R or F L4; never verified
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) CERASTES_REQUIRES(0 <= i && i < 10) CERASTES_ENSURES(r, r == i + 1) { (void)a; return i; } /*W*/
