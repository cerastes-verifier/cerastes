// audit C-c D: the old ordering text: the function of a quantifier
#include <cerastes.h>
CERASTES_PURE bool ordq(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a < b || a[i] >= 0; }
void f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_live(q) && cerastes_forall(ordq, p, q, n)) { (void)p; (void)q; (void)n; }
