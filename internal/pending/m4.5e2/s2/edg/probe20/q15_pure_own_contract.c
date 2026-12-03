#include <cerastes.h>

CERASTES_PURE int pf(const int *p, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n) && p < p + 1) { return n; }
