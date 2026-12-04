// audit C-f a14_ens_named_offset_con: en(p + 1, n - 1) in a requires: rejected
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int en(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && en(p + 1, n - 1) >= 0) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return p[0]; }
