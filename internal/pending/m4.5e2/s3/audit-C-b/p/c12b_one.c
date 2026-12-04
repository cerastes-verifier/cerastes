#include <cerastes.h>
CERASTES_PURE int pick(const int *a, int i) { return i; }
void f17(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && pick(&p[0], 0) == 0) { (void)p; }
