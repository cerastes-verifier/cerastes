#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool pair(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
int f(const int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(pair, p, p + 1, n - 1)) { return 0; }
