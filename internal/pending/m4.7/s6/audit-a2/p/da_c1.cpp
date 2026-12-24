#include "pre.h"
constexpr int gc = 5;
void d_constexpr2(struct cell *c, int v = gc + 1) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void t6(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_constexpr2(c); }
