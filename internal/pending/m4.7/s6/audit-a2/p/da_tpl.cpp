#include "pre.h"
int gbig = 7;
template <typename T> void tpl(struct cell *c, T u, T v = gbig + 1) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)u; (void)v; }
void t1(struct cell *c, int i) CERASTES_REQUIRES(cell(c) && 0 <= i && i < 9) CERASTES_ENSURES(cell(c)) { tpl<int>(c, i + 1); }
