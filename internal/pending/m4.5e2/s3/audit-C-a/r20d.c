// audit C-a item 6: p + 1 as a value inside a quantifier's trailing argument in a contract (refused: question 515)
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(int i, const int *a, int n, int t) { return !(0 <= i && i < n) || a[i] >= t; }
void r20(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && cerastes_forall(same, p, n, (p + 1 == q) ? 1 : 2)) { (void)p; (void)q; }
