#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int g(const int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_reads_range(p + 1, n)) { return p[1]; }
