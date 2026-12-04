// audit C-a item 8: &p[1] as a value in a function's decreases and a loop's decreases
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(int i, const int *a, int n, int t) { return !(0 <= i && i < n) || a[i] >= t; }
int r34(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_DECREASES((&p[1] == q) ? 1 : 2) { (void)p; (void)q; return 0; }
