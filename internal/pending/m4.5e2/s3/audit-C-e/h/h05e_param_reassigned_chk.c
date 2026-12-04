// audit C-e: a stepped pointer variable (check); expected F L6 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p; q = q + 1; CERASTES_CHECK(mn(q, n - 1) >= 0); return p[0]; }
int bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p; q++; CERASTES_CHECK(mn(q, n) >= 0); /*W L6: one past*/ return p[0]; }
