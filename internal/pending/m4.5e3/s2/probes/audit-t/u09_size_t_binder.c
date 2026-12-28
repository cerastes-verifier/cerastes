#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos_sz(size_t i, const struct P *p, size_t n) { return !(i < n) || p[i].x > 0; }
void f(const struct P *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n + 1) && n < 1000 && cerastes_forall(x_pos_sz, p, n))
    CERASTES_REQUIRES(100 / p[n].x >= 0)
{ (void)p; (void)n; }
