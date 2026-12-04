// audit C-d item 2: positive control for the callers of the v_s* probes: the offset `k` (0 or 1); lines 5 and 6 must be clean, line 4 holds the CHECK(0 == 1) that must fail
#include <cerastes.h>
// probe (line 4):
int f(int *p, int n, int k) CERASTES_REQUIRES(cerastes_owns_range(p + (k), n) && 1 <= n && n <= 3 && 0 <= k && k <= 1) CERASTES_ENSURES(r, cerastes_owns_range(p + (k), n)) { (void)p; (void)n; (void)k; CERASTES_CHECK(0 == 1); return 0; }
int caller(void) { int a[4] = {0, 0, 0, 0}; return f(a + 1, 2, 0); }
int caller2(int *q, int m) CERASTES_REQUIRES(cerastes_owns_range(q, m) && m == 4) CERASTES_ENSURES(r, cerastes_owns_range(q, m)) { (void)m; return f(q + 2, 2, 0); }
int caller3(int *q, int m) CERASTES_REQUIRES(cerastes_owns_range(q, m) && m == 4) CERASTES_ENSURES(r, cerastes_owns_range(q, m)) { (void)m; return f(q + 2, 2, 1); /* W: q[3..5) is one past */ }
