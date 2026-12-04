// audit C-e: the check workaround over a parameter; expected: F L6 L7 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p + 1; CERASTES_CHECK(mn(q, n - 1) == p[1]); return p[0]; }
int bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p + 1; CERASTES_CHECK(mn(q, n - 1) == p[0]); /*W L6*/ return p[0]; }
int bad2(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p + 1; CERASTES_CHECK(mn(q, n) == p[1]); /*W L7: one past*/ return p[0]; }
