// audit C-e: the same in a contract; expected F L6 only (or an older refusal)
#include <cerastes.h>
CERASTES_PURE bool gek(int i, const int *a, int k, int n) { return !(0 <= i && i < n) || a[i] >= k; }
CERASTES_PURE int mk(const int *a, int k, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(gek, a, k, n)) { return a[0]; }
int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(gek, p, 1, n) && mk(p, (p + 1 == p) ? 5 : 1, n) >= 1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(gek, p, 1, n) && mk(p, (p + 1 != p) ? 5 : 1, n) >= 1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; /*W L6: the precondition of mk does not follow*/ }
