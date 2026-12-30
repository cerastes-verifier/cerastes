#include <cerastes.h>
struct S { int x; int y; };
int r0(int *restrict p, int *restrict q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!!(p < q)) { int r = p < q; CERASTES_CHECK(r == 1); return r; }
int r1(void) { struct S s; return r0(&s.x, &s.y); }
int main(void) { return 0; }
