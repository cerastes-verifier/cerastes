#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int id(const int *p, int n) { return n; }
int f(const int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && id(p + 1, n) == n) { return 0; }
