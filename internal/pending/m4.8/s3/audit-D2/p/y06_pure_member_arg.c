#include <cerastes.h>
struct cfg { int scale; int step[3]; };
static const struct cfg cf = {2, {1, 2, 3}};
CERASTES_PURE int one(int a) CERASTES_ENSURES(r, r == 0 || r == 1) { return a < 5 ? 1 : 0; }
void k5(void) CERASTES_REQUIRES(one(cf.scale) == 1) { }
