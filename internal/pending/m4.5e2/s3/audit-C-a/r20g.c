// audit C-a item 6: &p[1] inside an index: the caller's side (the index is evaluated at the call with the arguments)
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(int i, const int *a, int n, int t) { return !(0 <= i && i < n) || a[i] >= t; }
int rd(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && cerastes_live(q) && p[(&p[1] == q) ? 1 : 2] == 5) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_live(q) && r == 5) { return q == p + 1 ? p[1] : p[2]; }
int caller(void) { int a[4] = {0, 5, 6, 0}; int x = rd(a, a + 1, 4); CERASTES_CHECK(x == 5); return x; }
int caller_wrong(void) { int a[4] = {0, 5, 6, 0}; return rd(a, a + 2, 4); }   // L6 must fail: precondition (a[2] is 6)
