#include <cerastes.h>
#include <stdlib.h>
struct N { int v; };
const int *f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_reads(*r) && r == p + 1) { (void)n; return p + 1; }
