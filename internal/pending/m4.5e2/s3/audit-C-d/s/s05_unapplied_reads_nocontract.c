// audit C-d item 3; expected: F L4 permission or R; never verified
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int getx0(const struct P *a) { return a->x; } /*W: reads without a permission*/
