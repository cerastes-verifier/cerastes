#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_reads_range(p + 1, n - 1)) { return 0; }
