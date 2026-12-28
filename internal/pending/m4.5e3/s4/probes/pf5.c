#include "pre.h"
void third_q(const int *p, const int *q, const int *g, const int *h, const int *k)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && cerastes_reads_range(q, 4))
    CERASTES_REQUIRES(cerastes_reads_range(g, 4) && cerastes_reads_range(h, 4) && cerastes_reads_range(k, 4))
    CERASTES_REQUIRES(cerastes_forall(pos_at, p, 4) && cerastes_forall(pos_at, h, 4))
    CERASTES_REQUIRES(100 / q[1] >= 0) // W div
    CERASTES_ENSURES(cerastes_reads_range(p, 4) && cerastes_reads_range(q, 4))
    CERASTES_ENSURES(cerastes_reads_range(g, 4) && cerastes_reads_range(h, 4) && cerastes_reads_range(k, 4))
    CERASTES_ENSURES(cerastes_forall(div_ok, g, 4)) // W div
{ (void)p; (void)q; (void)g; (void)h; (void)k; }
