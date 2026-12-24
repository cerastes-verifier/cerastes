#include "pre.h"
int gbig = 7;
constexpr int twice(int a, int b = 2) { return a * b; }
void d2(struct cell *c, int u, int v = 3, int *q = nullptr) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)u; (void)v; (void)q; }
template <typename T> void tpl(struct cell *c, T u, T v = T(3)) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)u; (void)v; }
void t1(struct cell *c, int i) CERASTES_REQUIRES(cell(c) && 0 <= i && i < 9) CERASTES_ENSURES(cell(c)) { d2(c, i + 1); d2(c, i + 1, i + 2); }
void t2(struct cell *c, int i) CERASTES_REQUIRES(cell(c) && 0 <= i && i < 9) CERASTES_ENSURES(cell(c)) { d2(c, twice(2), twice(3)); }
void t3(struct cell *c, int i) CERASTES_REQUIRES(cell(c) && 0 <= i && i < 9) CERASTES_ENSURES(cell(c)) { d2(c, i * 2, i + twice(2)); }
