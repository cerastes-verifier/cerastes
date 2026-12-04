// audit C-a item 6: &p[9] (no room) as a value inside a quantifier's trailing argument: is its bound row asserted?
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(int i, const int *a, int n, int t) { return !(0 <= i && i < n) || a[i] >= t; }
void r20(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && cerastes_live(q) && cerastes_forall(same, p, n, (&p[9] == q) ? 1 : 2)) { }
