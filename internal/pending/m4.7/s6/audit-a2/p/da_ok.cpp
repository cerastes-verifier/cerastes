#include "pre.h"
constexpr int gc = 5;
const int gk = 6;
void d_constexpr(struct cell *c, int v = gc) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_constv(struct cell *c, int v = gk) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d2(struct cell *c, int u, int v = 3, int *q = nullptr) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)u; (void)v; (void)q; }
void t5(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_constexpr(c); }
void t7(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_constv(c); }
void t1(struct cell *c, int i) CERASTES_REQUIRES(cell(c) && 0 <= i && i < 9) CERASTES_ENSURES(cell(c)) { d2(c, i + 1); d2(c, i + 1, i + 2); d2(c, gc + 1, i * 2); }
