#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int h(const int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_reads(p[1])) { return p[1]; }
