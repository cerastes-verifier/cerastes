#include "pre.h"
int gbig = 7;
int garr[3] = {1, 2, 3};
constexpr int gc = 5;
struct opt { int v = gbig; };
int inner(int a = gbig) { return a; }
void d_cast(struct cell *c, int v = (int)(long)gbig) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_conv(struct cell *c, short v = gbig) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_nested(struct cell *c, int v = inner()) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_arr(struct cell *c, int v = garr[1]) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_constexpr(struct cell *c, int v = gc) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_constexpr2(struct cell *c, int v = gc + 1) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_memb(struct cell *c, int v = opt{}.v) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
void d_two(struct cell *c, int u, int v = gbig + 1, int w = gbig) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)u; (void)v; (void)w; }
void d_paren(struct cell *c, int v = (gbig)) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { (void)v; }
int d_ret(struct cell *c, int v = gbig) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(r, cell(c)) { return v > 3 ? 1 : 0; }
void t1(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_cast(c); }
void t2(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_conv(c); }
void t3(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_nested(c); }
void t4(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_arr(c); }
void t5(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_constexpr(c); }
void t6(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_constexpr2(c); }
void t7(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_memb(c); }
void t8(struct cell *c, int i) CERASTES_REQUIRES(cell(c) && 0 <= i && i < 9) CERASTES_ENSURES(cell(c)) { d_two(c, i + 1); }
void t9(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { d_paren(c); }
int t10(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(r, cell(c)) { return d_ret(c); }
int t11(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(r, cell(c)) { int x = d_ret(c); x = d_ret(c); return x; }
