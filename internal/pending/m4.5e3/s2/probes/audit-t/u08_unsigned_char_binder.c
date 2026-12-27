#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos_uc(unsigned char i, const struct P *p) { return p[i].x > 0; }
void f(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 400) && cerastes_forall(x_pos_uc, p))
    CERASTES_REQUIRES(100 / p[300].x >= 0)
{ (void)p; }
